#include <fcntl.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <linux/kd.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include "cfg.h"
#include "fpga_io.h"
#include "offload.h"
#include "shmem.h"
#include "user_io.h"
#include "video.h"
#include "kiosk.h"
#include "kiosk_picture.h"
#include "kiosk_start.h"

#define PAGE_FILE   "starting.pic"  // first_page.py writes it: PAGE_MARK, 1 for square pixels, the border's color, then the pixels
#define PAGE_MARK   0x31455441      // "ATE1"
#define PAGE_WIDTH  320
#define PAGE_HEIGHT 240
#define BY_HAND     "open.ini"      // there when the list isn't to open at power-on
#define PICTURE     0x22001000      // the framebuffer: video_fb_enable
#define LIST_MS     100000          // the page stays at the longest: kiosk_lock.cpp takes it away before that

static char folder[1024] = {};
static bool page_up = false;

static bool first_start()
{
	if (!is_menu() || !kiosk_locked()) return false;
	// A list is there already: it was opened by a program that doesn't know KIOSK_STARTED_FILE.
	bool late = !access(KIOSK_ALIVE_FILE, F_OK);
	int fd = open(KIOSK_STARTED_FILE, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0644);
	if (fd < 0) return false;
	close(fd);
	return !late;
}

static const char *in_folder(const char *name)
{
	static char path[1100];
	snprintf(path, sizeof(path), "%s/%s", folder, name);
	return path;
}

static void console(int mode)
{
	int fd = open("/dev/tty1", O_RDWR | O_NOCTTY | O_CLOEXEC);
	if (fd < 0) return;
	ioctl(fd, KDSETMODE, mode);
	close(fd);
}

// "early" tells start.sh that user-startup.sh will call it again.
static void start_list()
{
	static char script[1100];
	strcpy(script, in_folder("start.sh"));
	if (access(script, R_OK)) return;
	pid_t child = fork();
	if (child > 0) waitpid(child, NULL, 0);
	if (child) return;
	setsid();
	if (fork()) _exit(0);
	cpu_set_t all;
	CPU_ZERO(&all);
	CPU_SET(0, &all);
	CPU_SET(1, &all);
	sched_setaffinity(0, sizeof(all), &all);
	int none = open("/dev/null", O_RDWR);
	for (int fd = 0; fd < 3; fd++) dup2(none, fd);
	for (int fd = 3; fd < 1024; fd++) close(fd);
	execl("/bin/sh", "sh", script, "early", NULL);
	_exit(1);
}

void kiosk_start_page()
{
	if (!page_up) return;
	int width = 0, height = 0;
	FILE *note = fopen(KIOSK_PICTURE_FILE, "r");
	if (!note) return;
	int count = fscanf(note, "%d %d", &width, &height);
	fclose(note);
	if (count != 2 || width > 4096 || !kiosk_picture_held()) return;
	uint32_t head[3];
	FILE *f = fopen(in_folder(PAGE_FILE), "rb");
	if (!f) return;
	static uint32_t page[PAGE_HEIGHT][PAGE_WIDTH];
	bool whole = fread(head, sizeof(head), 1, f) == 1 && head[0] == PAGE_MARK && fread(page, sizeof(page), 1, f) == 1;
	fclose(f);
	int down = height / PAGE_HEIGHT, along = head[1] ? down : 2;
	if (head[1] && width / PAGE_WIDTH < down) down = along = width / PAGE_WIDTH;
	if (!whole || down < 1 || width < PAGE_WIDTH * along) return;
	uint32_t *screen = (uint32_t *)shmem_map(PICTURE, width * height * 4);
	if (!screen) return;
	int left = (width - PAGE_WIDTH * along) / 2, top = (height - PAGE_HEIGHT * down) / 2;
	static uint32_t line[4096];
	for (int y = 0; y < height; y++)
	{
		int row = y < top ? -1 : (y - top) / down;
		bool inside = row >= 0 && row < PAGE_HEIGHT;
		for (int x = 0; x < width; x++)
		{
			int column = x < left ? -1 : (x - left) / along;
			line[x] = inside && column >= 0 && column < PAGE_WIDTH ? page[row][column] : head[1] ? head[2] : 0;
		}
		memcpy(screen + y * width, line, width * 4);
	}
	shmem_unmap(screen, width * height * 4);
}

void kiosk_start()
{
	if (!first_start()) return;
	strncpy(folder, getappname(), sizeof(folder) - 1);
	char *end = strrchr(folder, '/');
	if (!end) return;
	*end = 0;
	if (!access(in_folder(BY_HAND), F_OK)) return;
	start_list();
	if (!cfg.fb_terminal || video_is_direct()) return;       // direct video: the page would change the output over from the core to the scaler this early
	page_up = true;
	console(KD_GRAPHICS);       // Linux writes its start-up lines there
	kiosk_picture_hold(LIST_MS);
	video_fb_enable(1);
	offload_add_work(kiosk_start_page);     // after the work that sets the framebuffer's size, which clears it
}

void kiosk_start_over()
{
	if (page_up) console(KD_TEXT);
	page_up = false;
}
