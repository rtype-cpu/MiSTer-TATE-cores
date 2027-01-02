#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include "hardware.h"
#include "fpga_io.h"
#include "spi.h"
#include "user_io.h"
#include "video.h"
#include "cfg.h"
#include "shmem.h"
#include "kiosk.h"
#include "kiosk_picture.h"
#include "kiosk_start.h"

#define SHOWN_FILE  "/tmp/kiosk_picture_shown"             // from the old program to the new one: the picture is on
#define WRONG_FILE  "/tmp/kiosk_wrong_rate"                // a CRT's page once wasn't at 15 kHz: none any more until a restart
#define ON_CRT_FILE "/tmp/kiosk_on_crt"                    // a CRT has the page now, for a program that starts after a crash
#define RATES_FILE  "/tmp/kiosk_rates"                     // when it is there, each page on a CRT adds what was measured
#define MODE_FILE   "/sys/module/MiSTer_fb/parameters/mode" // writing it clears the framebuffer
#define PICTURE     0x22001000      // after the 32 MB for the cores and the 4 KB for the palette
#define BLACK       0x227E9000      // MiSTer's own background in the menu core, unused while a game runs
#define BLACK_SIZE  (1920 * 1080 * 4)
#define FORMAT      0x8016          // on, 32 bits, red first
#define LIST_MS     20000           // the game list isn't coming
#define LOADING_MS  150             // before that, how long a step will take is a guess
#define SMALL_ROM   65536           // settings and the like: sent at once
#define LEFT_MS     800             // a picture for less than that would only flash
#define CATCH_MS    250             // the page's place stays black until a CRT has caught the scaler's picture
#define STEADY_MS   80              // the new rate has to hold for some pictures before a CRT gets it
#define FIRST_MS    6000            // the game's first picture isn't waited for any longer
#define LOOK_MS     50
#define FRAME       0x20000000      // where the scaler puts the core's pictures, also while it shows ours (scaler.h)
#define FRAME_SIZE  (2048 * 3 * 1024)
#define OLD_MS      30              // some pictures at the clock from before
#define RATE_MS     300             // for each step: without it by then the CRT stays black
#define TIME_OFF    400             // of a picture's time in 10 ns. Ours is 1665210 or 1982998, the nearest ordinary modes 1666667 and 2000000
#define MODE_KHZ    12587           // the pixel clock of both
#define MODE_60HZ   "640,30,60,70,240,4,4,14,12587"        // both 15.73 kHz
#define MODE_50HZ   "640,30,60,70,288,6,4,14,12587"

struct note_t { int width, height, switches, pal; };

static bool same_mode(int width, int height)
{
	unsigned format = 0, rb = 0, stride = 0;
	int w = 0, h = 0;
	FILE *f = fopen(MODE_FILE, "r");
	if (!f) return false;
	int count = fscanf(f, "%u %u %d %d %u", &format, &rb, &w, &h, &stride);
	fclose(f);
	return count == 5 && format == 8888 && rb == 1 && w == width && h == height && stride == (unsigned)width * 4;
}

static bool read_note(note_t *note)
{
	FILE *f = fopen(KIOSK_PICTURE_FILE, "r");
	if (!f) return false;
	int count = fscanf(f, "%d %d %d %d", &note->width, &note->height, &note->switches, &note->pal);
	fclose(f);
	return count == 4;
}

static void write_note(int width, int height)
{
	// What the analog output needs before the picture. Never CONF_VGA_SCALER: until the new program has set the scaler up,
	// it runs at a size of its own, which isn't 15 kHz.
	int switches = 0;
	if (cfg.vga_sog) switches |= CONF_VGA_SOG;
	if (cfg.csync) switches |= CONF_CSYNC;
	if (cfg.vga_mode_int == 1) switches |= CONF_YPBPR;
	if (cfg.forced_scandoubler) switches |= CONF_FORCED_SCANDOUBLER;
	FILE *f = fopen(KIOSK_PICTURE_FILE ".new", "w");
	if (!f) return;
	bool written = fprintf(f, "%d %d %d %d\n", width, height, switches, cfg.menu_pal ? 1 : 0) > 0;
	if (!fclose(f) && written) rename(KIOSK_PICTURE_FILE ".new", KIOSK_PICTURE_FILE);
}

void kiosk_picture_size(int width, int height)
{
	if (is_menu()) write_note(width, height);
}

bool kiosk_picture_same(int width, int height) { return same_mode(width, height); }

void kiosk_picture_prepare(bool menu)
{
	sync();
	note_t note;
	if (!menu || !kiosk_locked() || !read_note(&note) || same_mode(note.width, note.height)) return;
	// The game had another size. What is in memory doesn't fit, so black it is.
	FILE *f = fopen(MODE_FILE, "w");
	if (!f) return;
	fprintf(f, "8888 1 %d %d %d\n", note.width, note.height, note.width * 4);
	fclose(f);
}

static void send_place(const note_t &note, int width, int height, unsigned picture = PICTURE)
{
	spi_uio_cmd_cont(UIO_SET_FBUF);
	spi_w(FORMAT);
	spi_w((uint16_t)picture);
	spi_w(picture >> 16);
	spi_w(note.width);
	spi_w(note.height);
	spi_w(0);
	spi_w(width - 1);
	spi_w(0);
	spi_w(height - 1);
	spi_w(note.width * 4);
	DisableIO();
}

void kiosk_picture_show(const char *core)
{
	note_t note;
	if (strcasecmp(core, "menu.rbf") || !kiosk_locked() || !is_fpga_ready(1)) return;
	if (!read_note(&note) || !same_mode(note.width, note.height)) return;

	if (note.switches) spi_uio_cmd16(UIO_BUT_SW, note.switches);
	send_place(note, 1, 1);                      // its place on an HDMI screen: known once the new program has read the settings
	spi_uio_cmd_cont(UIO_SET_STATUS2);
	spi_w(1 | note.pal << 4 | 0xB << 5);         // in reset, 50 Hz, framebuffer
	for (int i = 1; i < 8; i++) spi_w(0);
	DisableIO();

	FILE *f = fopen(SHOWN_FILE, "w");
	if (f) fclose(f);
}

static bool held = false;
static unsigned long held_end = 0;

bool kiosk_picture_held()
{
	static bool asked = false;
	if (!asked)
	{
		asked = true;
		held = !unlink(SHOWN_FILE);
		if (held) held_end = GetTimer(LIST_MS);
	}
	return held;
}

void kiosk_picture_hold(int ms)
{
	kiosk_picture_held();
	held = true;
	held_end = GetTimer(ms);
}

void kiosk_picture_status(char *status)
{
	static note_t note = {};
	static bool have_note = false;
	if (!kiosk_picture_held()) return;
	if (!have_note) have_note = read_note(&note);
	// The settings are read a little later than the first status is sent. main= is always among them: it names this program.
	int pal = cfg.main[0] ? cfg.menu_pal : note.pal;
	status[0] = (status[0] & ~0xF0) | (pal ? 0x10 : 0) | 0x60;
	status[1] |= 1;
}

void kiosk_picture_release() { held = false; }

void kiosk_picture_poll()
{
	if (!kiosk_picture_held() || (kiosk_locked() && !CheckTimer(held_end))) return;
	kiosk_picture_release();
	kiosk_start_over();
	video_fb_enable(0);
}

static enum { UNKNOWN, WAITING, SHOWN, HOLDING, OFF } loading = UNKNOWN;
static bool other_mode = false;
static bool ended = false;
static bool left_mode = false;                              // the page is gone and the scaler still has its mode
static uint32_t lowest = 0, highest = 0, readings = 0;     // of the picture's time while a CRT has the page
static uint32_t page_time = 0;                              // what it has to be
static int modes = 0;

static bool loading_asked(bool *crt, bool *page, bool *much)
{
	char screen[16] = {}, size[16] = {};
	FILE *f = fopen(KIOSK_LOADING_FILE, "r");
	if (!f) return false;
	bool asked = fscanf(f, "%15s %15s", screen, size) >= 1 && kiosk_locked() && !is_menu();
	fclose(f);
	*crt = !strcmp(screen, "crt");
	*page = (*crt && access(WRONG_FILE, F_OK)) || !strcmp(screen, "hdmi");
	*much = !strcmp(size, "large");
	return asked;
}

static void loading_note(int read, int sent)
{
	FILE *f = fopen(KIOSK_LOADING_FILE ".new", "w");
	if (!f) return;
	bool written = fprintf(f, "%d %d\n", read, sent) > 0;
	if (!fclose(f) && written) rename(KIOSK_LOADING_FILE ".new", KIOSK_LOADING_FILE);
}

static bool near(uint32_t time, uint32_t wanted, uint32_t off) { return time && time + off >= wanted && time <= wanted + off; }

// Waits until the scaler's pictures have taken the wanted time for a while, 0: any time that stays the same. Returns the last time either way.
static bool wait_for_time(uint32_t wanted, uint32_t off, int steady_ms, uint32_t *last)
{
	unsigned long end = GetTimer(RATE_MS), steady = 0;
	*last = 0;
	while (!CheckTimer(end))
	{
		uint32_t time = video_scaler_time();
		bool good = wanted ? near(time, wanted, off) : near(time, *last, *last / 100);
		*last = time;
		if (!good) steady = 0;
		else if (!steady) steady = GetTimer(steady_ms);
		else if (CheckTimer(steady)) return true;
		usleep(5000);
	}
	return false;
}

static void mode_back()
{
	video_set_for_now(NULL);
	user_io_send_buttons(1);
}

// Puts the scaler into a 15 kHz mode and proves it. The time of a picture alone doesn't: at 60 Hz it is almost the same in every mode. So the
// scaler first gets the new size with the clock it has. The time of a picture then tells how many dots it has: 209600 with 262 lines, where
// the smallest ordinary mode has 420000. After that comes the same size with its own clock, and the exact time proves the clock.
static bool to_15khz(bool pal)
{
	const char *mode = pal ? MODE_50HZ : MODE_60HZ;
	uint32_t before = 0, between = 0, last = 0;
	int dots = video_dots();
	if (!wait_for_time(0, 0, OLD_MS, &before) || dots <= 0)
	{
		printf("Scaler: %d dots, can't be measured (%u): no loading page.\n", dots, before);
		return false;
	}
	video_set_for_now(mode, true);
	int new_dots = video_dots();
	uint32_t wanted = (uint32_t)((uint64_t)before * new_dots / dots);
	page_time = (uint32_t)(new_dots * 100000ULL / MODE_KHZ);
	bool sure = new_dots == (pal ? 312 : 262) * 800 && dots > new_dots * 3 / 2 && wait_for_time(wanted, wanted / 50, OLD_MS, &between);
	printf("Scaler: %d dots took %u, %d dots at the same clock %u, expected %u\n", dots, before, new_dots, between, wanted);
	if (sure)
	{
		video_set_for_now(mode);
		modes = video_modes_sent();
		user_io_send_buttons(1);        // starts the new clock. A core that draws starts it by itself too, up to two pictures later
		sure = wait_for_time(page_time, TIME_OFF, STEADY_MS, &last);
		printf("Scaler: %d dots at their own clock %u, expected %u\n", new_dots, last, page_time);
	}
	if (sure) return true;
	printf("The scaler isn't proven to be at 15 kHz: no loading page.\n");
	mode_back();
	return false;
}

static void crt_back()
{
	set_vga_fb(0);
	unlink(ON_CRT_FILE);
}

static bool black_there(const note_t &note)
{
	int size = note.width * note.height * 4;
	if (size <= 0 || size > BLACK_SIZE) return false;
	static void *black = NULL;
	if (!black) black = shmem_map(BLACK, BLACK_SIZE);
	if (black) memset(black, 0, size);
	return black != NULL;
}

static bool page_right();

// A CRT gets the picture by way of the scaler, which has to run at 15 kHz before it reaches the analog output. An HDMI screen on
// the same MiSTer would follow into that mode, so then the CRT stays black.
// The scaler goes over to another place in the middle of a picture, which comes out garbled, and a CRT needs some pictures to catch the new
// ones. Both happen with a black picture of the same size. After that only the address changes.
static bool loading_show(bool crt)
{
	note_t note;
	if (!read_note(&note) || !same_mode(note.width, note.height)) return false;
	other_mode = crt && !cfg.vga_scaler;
	if (other_mode)
	{
		bool pal = note.height == 288;
		if (video_is_direct() || cfg.forced_scandoubler || cfg.fb_terminal != 2 || cfg.vrr_mode || video_hdmi_answers()) return false;
		if (note.width != 640 || (note.height != 240 && !pal)) return false;
		if (!to_15khz(pal)) return false;
	}
	int width, height;
	video_get_size(&width, &height);
	send_place(note, width, height, black_there(note) ? BLACK : PICTURE);
	if (other_mode)
	{
		usleep(LOOK_MS * 1000);
		FILE *f = fopen(ON_CRT_FILE, "w");
		if (f) fclose(f);
		set_vga_fb(1);
	}
	for (int ms = 0; ms < CATCH_MS; ms += LOOK_MS)
	{
		usleep(LOOK_MS * 1000);
		if (!page_right()) return false;
	}
	send_place(note, width, height);
	return true;
}

bool kiosk_loading_off()
{
	static bool first = true;
	if (first && !access(ON_CRT_FILE, F_OK) && is_fpga_ready(1)) crt_back();
	first = false;
	if (!other_mode || (loading != SHOWN && loading != HOLDING)) return false;
	loading = OFF;
	crt_back();
	spi_uio_cmd16(UIO_SET_FBUF, 0);
	if (ended) unlink(KIOSK_LOADING_FILE);
	left_mode = true;
	return true;
}

void kiosk_loading_stays()
{
	if (left_mode) mode_back();
}

void kiosk_loading_new_mode()
{
	// An HDMI screen was plugged in, or somebody asked for a mode.
	if (kiosk_loading_off()) printf("The scaler gets another mode: the loading page goes.\n");
	left_mode = false;
}

static void page_off()
{
	loading = OFF;
	if (other_mode) crt_back();
	spi_uio_cmd16(UIO_SET_FBUF, 0);
	if (other_mode) mode_back();
	if (!other_mode || !readings) return;
	printf("Loading page: a picture took %u to %u, expected %u, %u readings.\n", lowest, highest, page_time, readings);
	FILE *f = access(RATES_FILE, F_OK) ? NULL : fopen(RATES_FILE, "a");
	if (!f) return;
	fprintf(f, "%u %u %u %u\n", lowest, highest, page_time, readings);
	fclose(f);
}

// For as long as a CRT has the page: the scaler was given no other mode since ours was proven, and its pictures still take the same
// time. Takes the page away should that ever be wrong. While MiSTer is busy with a long file nobody looks, but nobody gives the
// scaler another mode then either.
static bool page_right()
{
	if (!other_mode) return true;
	uint32_t time = video_scaler_time();
	if (!time)          // not measured isn't wrong yet
	{
		usleep(20000);
		time = video_scaler_time();
	}
	if (!readings++ || time < lowest) lowest = time;
	if (time > highest) highest = time;
	bool same = modes == video_modes_sent();
	if (same && near(time, page_time, TIME_OFF)) return true;
	page_off();
	FILE *f = fopen(WRONG_FILE, "w");
	if (f)
	{
		fprintf(f, "%u %u %d\n", time, page_time, same);
		fclose(f);
	}
	return false;
}

void kiosk_loading(const char *title, int current, int max)
{
	static bool crt = false;
	static unsigned long start = 0;      // of this step: reading the files, or sending one ROM
	static int done[2] = {};
	static bool asked = false;
	if (loading == UNKNOWN)
	{
		bool page = false, much = false;
		asked = loading_asked(&crt, &page, &much);
		loading = asked && page ? WAITING : OFF;
		if (asked) loading_note(0, 0);
		if (loading == WAITING && much) loading = loading_show(crt) ? SHOWN : OFF;
	}
	if (!asked || ended) return;
	static unsigned long look = 0;
	if (loading == SHOWN && CheckTimer(look))
	{
		look = GetTimer(LOOK_MS);
		page_right();
	}
	if (max <= 0 || !title)
	{
		start = GetTimer(0);
		return;
	}
	bool sending = !strcmp(title, "Sending");
	if (sending && max < SMALL_ROM) return;
	int percent = (int)((int64_t)current * 100 / max);
	if (percent > 100) percent = 100;
	bool more = percent > done[sending];
	if (more) done[sending] = percent;
	if (more) loading_note(done[0], done[1]);
	if (loading != WAITING || percent <= 0) return;
	unsigned long passed = GetTimer(0) - start;
	if (passed < LOADING_MS || passed * (100 - percent) < (unsigned long)LEFT_MS * percent) return;
	loading = loading_show(crt) ? SHOWN : OFF;
}

static void loading_finish()
{
	if (loading == HOLDING) page_off();
	loading = OFF;
	unlink(KIOSK_LOADING_FILE);
}

// The core has put out two new pictures in a row that aren't black. A single one can be what the ROMs left in its memory.
static bool game_draws()
{
	static uint8_t *frame = NULL;
	static int number = -1, good = 0;
	if (!frame) frame = (uint8_t *)shmem_map(FRAME, FRAME_SIZE);
	if (!frame) return true;

	uint8_t head[16], line[2048 * 3];
	memcpy(head, frame, sizeof(head));
	int first = head[2] << 8 | head[3], width = (head[6] << 8 | head[7]) * 3, height = head[8] << 8 | head[9], stride = head[10] << 8 | head[11];
	if (head[0] != 1 || head[1] != 1 || !width || width > (int)sizeof(line) || height < 32 || stride < width || first + stride * height > FRAME_SIZE) return false;
	int before = number;
	number = head[5] >> 5;
	if (before < 0 || before == number) return false;

	int lit = 0, rows = 0;
	for (int y = height / 48; y < height; y += height / 24, rows++)
	{
		memcpy(line, frame + first + y * stride, width);
		for (int x = 0; x < width; x++) lit += line[x] > 48;
	}
	good = lit > width * rows / 250 ? good + 1 : 0;
	return good >= 2;
}

bool kiosk_loading_starts() { return !ended && kiosk_locked(); }

bool kiosk_loading_holds() { return loading == HOLDING; }

void kiosk_loading_poll(bool leave)
{
	static unsigned long end = 0, look = 0;
	if (!ended)
	{
		ended = true;
		if (loading == SHOWN)
		{
			loading = HOLDING;
			end = GetTimer(FIRST_MS);
		}
		else loading_finish();
	}
	if (loading != HOLDING || !CheckTimer(look)) return;
	look = GetTimer(LOOK_MS);
	if (!page_right() || leave || !kiosk_locked() || CheckTimer(end) || game_draws()) loading_finish();
}
