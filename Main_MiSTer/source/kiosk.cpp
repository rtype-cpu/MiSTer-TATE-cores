#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "hardware.h"
#include "fpga_io.h"
#include "osd.h"
#include "spi.h"
#include "user_io.h"
#include "support.h"
#include "video.h"
#include "input.h"
#include "joymapping.h"
#include "kiosk.h"

#define HOLD_SHOW_MS  2000
#define HOLD_EXIT_MS  5000
#define BAR_CELLS     20

static int hold_dev = -1;
static unsigned long hold_show = 0;
static unsigned long hold_exit = 0;
static bool bar_visible = false;
static bool scores_saved = false;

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

// "kiosk_fb 1" / "kiosk_fb 0" in /dev/MiSTer_cmd: show or hide the Linux framebuffer in the menu core.
void kiosk_fb(bool enable)
{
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

void kiosk_poll()
{
	static int last_cells = -1;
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
		fpga_load_rbf(NULL);
		return;
	}
	int left = (int)(hold_exit - GetTimer(0));
	int cells = BAR_CELLS - left * BAR_CELLS / (HOLD_EXIT_MS - HOLD_SHOW_MS);
	if (cells != last_cells) { last_cells = cells; draw_bar(cells); }
}
