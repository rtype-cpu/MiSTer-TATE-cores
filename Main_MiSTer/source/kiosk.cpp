#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hardware.h"
#include "fpga_io.h"
#include "osd.h"
#include "spi.h"
#include "user_io.h"
#include "support.h"
#include "video.h"
#include "cfg.h"
#include "input.h"
#include "joymapping.h"
#include "kiosk.h"
#include "kiosk_turned.h"
#include "kiosk_input.h"
#include "kiosk_flip.h"
#include "kiosk_picture.h"

#define HOLD_SHOW_MS  2000
#define HOLD_EXIT_MS  5000
#define BAR_CELLS     20

static int hold_dev = -1;
static unsigned long hold_show = 0;
static unsigned long hold_exit = 0;
static bool bar_visible = false;
static bool scores_saved = false;
static char next_core[1024] = {};        // what to load once the scores of this game are saved
static unsigned long save_end = 0;

bool kiosk_locked()
{
	static bool locked = true;
	static unsigned long timer = 0;
	if (!timer || CheckTimer(timer))
	{
		timer = GetTimer(500);
		locked = access(KIOSK_UNLOCK_FILE, F_OK) != 0;
	}
	return locked;
}

bool kiosk_hides_messages()
{
	return kiosk_locked() && is_menu() && video_fb_state();
}

void kiosk_start_button(int dev, int pressed)
{
	if (pressed && hold_dev < 0)
	{
		hold_dev = dev;
		hold_show = GetTimer(HOLD_SHOW_MS);
		hold_exit = GetTimer(HOLD_EXIT_MS);
	}
	else if (!pressed && hold_dev == dev) hold_dev = -1;
}

bool kiosk_bar_visible() { return bar_visible; }

// The lock came back while the OSD was open: drop any button mapping in progress and
// let every device read its saved map again. Nothing is saved or deleted.
void kiosk_close_osd()
{
	if (mapping)
	{
		mapping_dev = -1;
		finish_map_setting(1);
		for (int i = 0; i < NUMDEV; i++)
		{
			input[i].has_map = 0;
			input[i].has_mmap = 0;
			input[i].has_kbdmap = 0;
			input[i].has_advanced_map = false;
		}
	}
	OsdDisable();
}

static void note(const char *path, int value, int *noted)
{
	char temp[64];
	if (value == *noted) return;
	snprintf(temp, sizeof(temp), "%s.new", path);
	FILE *f = fopen(temp, "w");
	if (!f) return;
	bool written = fprintf(f, "%d\n", value) > 0;
	if (!fclose(f) && written && !rename(temp, path)) *noted = value;
}

static void note_screens()
{
	static int direct = -1, hdmi = -1;
	note(KIOSK_HDMI_FILE, video_hdmi_answers(), &hdmi);
	note(KIOSK_DIRECT_FILE, video_is_direct(), &direct);
}

// "kiosk_fb 1" / "kiosk_fb 0" in /dev/MiSTer_cmd: show or hide the Linux framebuffer in the menu core.
void kiosk_fb(bool enable)
{
	note_screens();
	kiosk_picture_release();
	if (is_menu()) video_fb_enable(enable);
}

static void draw_bar(int cells)
{
	char line[40];
	for (int i = 0; i < OsdGetSize(); i++) OsdWrite(i);
	OsdWrite(1, "         BACK TO MENU");
	int n = sprintf(line, "    ");
	for (int i = 0; i < BAR_CELLS; i++) line[n++] = i < cells ? 0x7F : '.';
	line[n] = 0;
	OsdWrite(3, line);
	OsdWrite(5, "      Keep holding Start");
	OsdWrite(6, "     Let go to play on");
}

static struct { char opt[32]; int ex; uint32_t was, now; } unturned[4];
static int unturned_count = 0;
static bool turned_game = false;

static bool is_turned_game(const char *mra)
{
	char path[1024] = {};
	FILE *f = fopen(KIOSK_TURNED_FILE, "r");
	if (!f) return false;
	size_t len = fread(path, 1, sizeof(path) - 1, f);
	fclose(f);
	char *rotate = strchr(path, '\n');
	if (rotate) *rotate++ = 0;
	if (!len || strcmp(path, mra)) return false;
	if (!rotate) return true;
	if (cfg.vga_scaler) return false;	// a CRT gets the turned picture too
	if (!cfg.osd_rotate) cfg.osd_rotate = atoi(rotate);
	return true;
}

// Finds the next option of the core from index i on: its bits in opt, the text the menu shows as result.
static const char *next_option(int *i, char *opt, int size, int *ex)
{
	char *p;
	while (*i < 512 && (p = user_io_get_confstr((*i)++)))
	{
		while (p[0] && p[1] && strchr("HhDd", p[0])) p += 2;
		if (p[0] == 'P' && p[1]) p += 2;
		if (p[0] != 'O' && p[0] != 'o') continue;
		*ex = p[0] == 'o';
		p += (p[1] == 'X') ? 2 : 1;
		char *item = strchr(p, ',');
		if (!item || item - p >= size) continue;
		snprintf(opt, size, "%.*s", (int)(item - p), p);
		return item + 1;
	}
	return NULL;
}

// Cores with a line for vertical games and one for the others on the same bits: is there one that ships turned?
static bool has_turned_twin(const char *opt, int ex)
{
	char other[32];
	int other_ex, i = 2;
	while (const char *item = next_option(&i, other, sizeof(other), &other_ex))
	{
		if (other_ex == ex && !strcmp(other, opt) && kiosk_ships_turned(item)) return true;
	}
	return false;
}

static void unturn(int (*choose)(const char *, int))
{
	char opt[32];
	int ex, i = 2;
	while (const char *item = next_option(&i, opt, sizeof(opt), &ex))
	{
		uint32_t value = user_io_status_get(opt, ex);
		int now = choose(item, value);
		if (now < 0 || unturned_count >= 4) continue;
		if (!kiosk_ships_turned(item) && has_turned_twin(opt, ex)) continue;
		auto &u = unturned[unturned_count++];
		strcpy(u.opt, opt);
		u.ex = ex;
		u.was = value;
		u.now = now;
		printf("Turned screen: option %s: %u -> %d\n", opt, value, now);
		user_io_status_set(opt, now, ex);
	}
}

void kiosk_keep_unturned(const char *mra)
{
	unturned_count = 0;
	turned_game = !video_is_direct() && is_turned_game(mra);
	if (turned_game) unturn(kiosk_unturned_value);
}

// The core says that it still turns the picture: its labels may name the screen.
static void check_still_turned()
{
	static unsigned long timer = 0;
	if (!turned_game || !video_get_rotated()) { timer = 0; return; }
	if (!timer) timer = GetTimer(1000);
	if (!CheckTimer(timer)) return;
	turned_game = false;
	unturn(kiosk_other_orientation);
}

void kiosk_status_to_save(char *status, int size)
{
	for (int i = 0; i < unturned_count; i++)
	{
		int start, end;
		if (user_io_status_get(unturned[i].opt, unturned[i].ex) != unturned[i].now) continue;
		if (!user_io_status_bits(unturned[i].opt, &start, &end, unturned[i].ex)) continue;
		for (int bit = start; bit <= end && bit < size * 8; bit++)
		{
			char mask = 1 << (bit % 8);
			if (unturned[i].was >> (bit - start) & 1) status[bit / 8] |= mask;
			else status[bit / 8] &= ~mask;
		}
	}
	if (size == KIOSK_STATUS_SIZE) kiosk_flip_unset(status);
}

static void load_core(const char *path)
{
	kiosk_picture_prepare(false);
	if (isXmlName(path)) xml_load(path);
	else fpga_load_rbf(path);
}

// With the OSD open, as while Start is held: only then do cores hand out their scores.
void kiosk_load_core(const char *path)
{
	if (!kiosk_locked() || !kiosk_input_used() || !is_arcade() || !arcade_has_nvm())
	{
		load_core(path);
		return;
	}
	snprintf(next_core, sizeof(next_core), "%s", path);
	save_end = GetTimer(HOLD_EXIT_MS - HOLD_SHOW_MS);
	OsdSetSize(8);
	OsdSetTitle("Next game");
	OsdEnable(0);
	for (int i = 0; i < OsdGetSize(); i++) OsdWrite(i);
	OsdWrite(3, "        SAVING SCORES");
}

static void save_then_load()
{
	bool ready = spi_uio_cmd(UIO_CHK_UPLOAD);
	if (ready) arcade_nvm_save();
	else if (!CheckTimer(save_end)) return;
	OsdDisable();
	char path[sizeof(next_core)];
	strcpy(path, next_core);
	next_core[0] = 0;
	load_core(path);
}

void kiosk_poll()
{
	static int last_cells = -1;
	note_screens();
	kiosk_loading_poll(hold_dev >= 0);
	kiosk_picture_poll();
	kiosk_input_poll();
	check_still_turned();
	if (next_core[0])
	{
		save_then_load();
		return;
	}
	if (is_menu() || (user_io_osd_is_visible() && !bar_visible)) hold_dev = -1;
	if (hold_dev < 0)
	{
		if (bar_visible) OsdDisable();
		bar_visible = false;
		return;
	}
	if (!CheckTimer(hold_show)) return;
	if (!bar_visible)
	{
		OsdSetSize(8);
		OsdSetTitle("Exit");
		OsdEnable(0);
		bar_visible = true;
		last_cells = -1;
		scores_saved = false;
	}
	if (!scores_saved && is_arcade() && spi_uio_cmd(UIO_CHK_UPLOAD))
	{
		arcade_nvm_save();
		scores_saved = true;
	}
	if (CheckTimer(hold_exit))
	{
		hold_dev = -1;
		kiosk_picture_prepare(true);
		fpga_load_rbf(NULL);
		return;
	}
	int left = (int)(hold_exit - GetTimer(0));
	int cells = BAR_CELLS - left * BAR_CELLS / (HOLD_EXIT_MS - HOLD_SHOW_MS);
	if (cells != last_cells) { last_cells = cells; draw_bar(cells); }
}
