#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include "hardware.h"
#include "user_io.h"
#include "video.h"
#include "kiosk_lock.h"
#include "kiosk_picture.h"
#include "kiosk_start.h"

#define LIST_MS   90000     // the menu core is loaded and the game list still hasn't asked for the screen
#define HANG_MS   60000     // the list has the screen and shows no sign of life
#define LOOK_MS   500
#define FRESH_S   10        // a list that runs wrote its last sign of life within this time

static bool locked = true;
static bool no_list = false;        // unlocked because the list didn't come. It still gets the screen when it comes late
static bool list_shown = false;
static unsigned long hang_end = 0;

static bool file_there() { return !access(KIOSK_UNLOCK_FILE, F_OK); }

static void unlock_for_good(const char *why)
{
	printf("MiSTer's menu opens: %s.\n", why);
	FILE *f = fopen(KIOSK_UNLOCK_FILE, "w");
	if (f)
	{
		fprintf(f, "%s\n", why);
		fclose(f);
	}
	locked = false;
}

bool kiosk_locked()
{
	static unsigned long timer = 0;
	if (CheckTimer(timer))
	{
		timer = GetTimer(LOOK_MS);
		locked = !no_list && !file_there();
	}
	return locked;
}

void kiosk_lock_list(bool shown)
{
	list_shown = shown;
	hang_end = GetTimer(HANG_MS);     // a list that starts again needs time for its first sign of life
	if (!shown || !no_list) return;
	printf("The game list came late and gets the screen.\n");
	no_list = false;
	locked = !file_there();
}

void kiosk_lock_used()
{
	if (no_list && !file_there()) unlock_for_good("the game list didn't start");
}

static bool list_was_left()
{
	char text[16] = {};
	FILE *f = fopen(KIOSK_UNLOCK_FILE, "r");
	if (!f) return false;
	size_t size = fread(text, 1, sizeof(text) - 1, f);
	fclose(f);
	return size == strlen(KIOSK_LEFT) && !strcmp(text, KIOSK_LEFT);
}

static bool list_lives()
{
	struct stat st;
	if (stat(KIOSK_ALIVE_FILE, &st)) return false;
	time_t age = time(NULL) - st.st_mtime;
	return age >= 0 && age <= FRESH_S;
}

bool kiosk_lock_again()
{
	if (!list_was_left() || !list_lives() || unlink(KIOSK_UNLOCK_FILE)) return false;
	no_list = false;
	locked = true;
	return true;
}

static bool list_hangs()
{
	static char last[64] = {};
	char now[64] = {};
	FILE *f = fopen(KIOSK_ALIVE_FILE, "r");
	if (f)
	{
		if (!fgets(now, sizeof(now), f)) now[0] = 0;
		fclose(f);
	}
	// Empty: not there, or just being written.
	if (!list_shown || !f || (now[0] && strcmp(now, last)))
	{
		if (now[0]) strcpy(last, now);
		hang_end = GetTimer(HANG_MS);
		return false;
	}
	return CheckTimer(hang_end);
}

void kiosk_lock_poll()
{
	static unsigned long list_end = 0, look = 0;
	if (!is_menu()) return;
	if (!list_end) list_end = GetTimer(LIST_MS);
	if (!kiosk_locked())
	{
		// The list was stopped with its picture up: it would hide the menu. Only once, the scripts use the same screen.
		if (list_shown) video_fb_enable(0);
		list_shown = false;
		list_end = GetTimer(LIST_MS);     // once the lock is back
		return;
	}
	if (list_shown) list_end = GetTimer(LIST_MS);
	if (!CheckTimer(look)) return;
	look = GetTimer(LOOK_MS);
	if (list_hangs()) unlock_for_good("the game list stopped answering");
	else if (CheckTimer(list_end))
	{
		printf("MiSTer's menu opens: no game list for %d s.\n", LIST_MS / 1000);
		no_list = true;
		locked = false;
		kiosk_picture_release();
		kiosk_start_over();
		video_fb_enable(0);
	}
}
