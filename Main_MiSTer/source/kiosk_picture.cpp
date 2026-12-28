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
#include "kiosk.h"
#include "kiosk_picture.h"

#define SHOWN_FILE  "/tmp/kiosk_picture_shown"             // from the old program to the new one: the picture is on
#define MODE_FILE   "/sys/module/MiSTer_fb/parameters/mode" // writing it clears the framebuffer
#define PICTURE     0x22001000      // after the 32 MB for the cores and the 4 KB for the palette
#define FORMAT      0x8016          // on, 32 bits, red first
#define LIST_MS     20000           // the game list isn't coming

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

void kiosk_picture_show(const char *core)
{
	note_t note;
	if (strcasecmp(core, "menu.rbf") || !kiosk_locked() || !is_fpga_ready(1)) return;
	if (!read_note(&note) || !same_mode(note.width, note.height)) return;

	if (note.switches) spi_uio_cmd16(UIO_BUT_SW, note.switches);
	spi_uio_cmd_cont(UIO_SET_FBUF);
	spi_w(FORMAT);
	spi_w((uint16_t)PICTURE);
	spi_w(PICTURE >> 16);
	spi_w(note.width);
	spi_w(note.height);
	for (int i = 0; i < 4; i++) spi_w(0);        // its place on an HDMI screen: known once the new program has read the settings
	spi_w(note.width * 4);
	DisableIO();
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
