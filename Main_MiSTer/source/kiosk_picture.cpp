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

#define SHOWN_FILE  "/tmp/kiosk_picture_shown"             // from the old program to the new one: the picture is on
#define WRONG_FILE  "/tmp/kiosk_wrong_rate"                // a CRT's page once wasn't at 15 kHz: none any more until a restart
#define RATES_FILE  "/tmp/kiosk_rates"                     // when it is there, each page on a CRT adds what was measured
#define MODE_FILE   "/sys/module/MiSTer_fb/parameters/mode" // writing it clears the framebuffer
#define PICTURE     0x22001000      // after the 32 MB for the cores and the 4 KB for the palette
#define FORMAT      0x8016          // on, 32 bits, red first
#define LIST_MS     20000           // the game list isn't coming
#define LOADING_MS  150             // before that, how long a step will take is a guess
#define SMALL_ROM   65536           // settings and the like: sent at once
#define LEFT_MS     800             // a picture for less than that would only flash
#define STEADY_MS   60              // the new rate has to hold for some pictures before a CRT gets it
#define FIRST_MS    6000            // the game's first picture isn't waited for any longer
#define LOOK_MS     50
#define FRAME       0x20000000      // where the scaler puts the core's pictures, also while it shows ours (scaler.h)
#define FRAME_SIZE  (2048 * 3 * 1024)
#define RATE_MS     300             // without it by then the CRT stays black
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

bool kiosk_picture_size(int width, int height)
{
	if (is_menu()) write_note(width, height);
	return kiosk_locked() && same_mode(width, height);
}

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

static void send_place(const note_t &note, int width, int height)
{
	spi_uio_cmd_cont(UIO_SET_FBUF);
	spi_w(FORMAT);
	spi_w((uint16_t)PICTURE);
	spi_w(PICTURE >> 16);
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
	video_fb_enable(0);
}

static enum { UNKNOWN, WAITING, SHOWN, HOLDING, OFF } loading = UNKNOWN;
static bool other_mode = false;
static bool ended = false;
static uint32_t lowest = 0, highest = 0, readings = 0;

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

static uint32_t rate_of(uint32_t time, int lines) { return time ? (uint32_t)(lines * 100000000LL / time) : 0; }
static bool is_15khz(uint32_t hz) { return hz >= 15600 && hz <= 15900; }

// The core starts the scaler's new pixel clock only after the next command with the switches, so they are sent once before the
// analog output changes over. Until then the new lines run at the old clock, which is far from 15 kHz.
static bool at_15khz(int lines, uint32_t before)
{
	bool changed = false;            // the time from before the change may look right, and stays while no new picture comes
	user_io_send_buttons(1);
	unsigned long end = GetTimer(RATE_MS), steady = 0;
	while (!CheckTimer(end))
	{
		usleep(5000);
		uint32_t time = video_scaler_time();
		if (time != before) changed = true;
		if (!changed || !is_15khz(rate_of(time, lines))) steady = 0;
		else if (!steady) steady = GetTimer(STEADY_MS);
		else if (CheckTimer(steady)) return true;
	}
	printf("The scaler isn't at 15 kHz: no loading page.\n");
	return false;
}

static void mode_back()
{
	video_set_for_now(NULL);
	user_io_send_buttons(1);
}

// A CRT gets the picture by way of the scaler, which has to run at 15 kHz before it reaches the analog output. An HDMI screen on
// the same MiSTer would follow into that mode, so then the CRT stays black.
static bool loading_show(bool crt)
{
	note_t note;
	if (!read_note(&note) || !same_mode(note.width, note.height)) return false;
	other_mode = crt && !cfg.vga_scaler;
	if (other_mode)
	{
		bool pal = note.height == 288;
		if (video_is_direct() || cfg.forced_scandoubler || cfg.fb_terminal != 2 || video_hdmi_answers()) return false;
		if (note.width != 640 || (note.height != 240 && !pal)) return false;
		uint32_t before = video_scaler_time();
		video_set_for_now(pal ? MODE_50HZ : MODE_60HZ);
		if (!at_15khz(pal ? 312 : 262, before))
		{
			mode_back();
			return false;
		}
	}
	int width, height;
	video_get_size(&width, &height);
	send_place(note, width, height);
	if (other_mode) set_vga_fb(1);
	return true;
}

static void page_off()
{
	if (other_mode) set_vga_fb(0);
	spi_uio_cmd16(UIO_SET_FBUF, 0);
	if (other_mode) mode_back();
	if (!other_mode || !readings) return;
	printf("Loading page: %u to %u Hz, %u readings.\n", lowest, highest, readings);
	FILE *f = access(RATES_FILE, F_OK) ? NULL : fopen(RATES_FILE, "a");
	if (!f) return;
	fprintf(f, "%u %u %u\n", lowest, highest, readings);
	fclose(f);
}

// Looks at the rate for as long as a CRT has the page, and takes the page away should it ever be wrong.
static bool page_right()
{
	if (!other_mode) return true;
	note_t note;
	uint32_t time = video_scaler_time();
	if (!time) time = video_scaler_time();          // not measured isn't wrong yet
	uint32_t hz = read_note(&note) ? rate_of(time, note.height == 288 ? 312 : 262) : 0;
	if (!readings++ || hz < lowest) lowest = hz;
	if (hz > highest) highest = hz;
	if (is_15khz(hz)) return true;
	page_off();
	loading = OFF;
	FILE *f = fopen(WRONG_FILE, "w");
	if (f)
	{
		fprintf(f, "%u\n", hz);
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

// The core has put out a new picture and it isn't black.
static bool game_draws()
{
	static uint8_t *frame = NULL;
	static int number = -1;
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
	return lit > width * rows / 250;
}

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
