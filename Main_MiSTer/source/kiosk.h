#ifndef KIOSK_H
#define KIOSK_H

#include "kiosk_lock.h"

// The game. A second line tells that a CRT may be connected too, and holds the osd_rotate to use when MiSTer.ini has none.
#define KIOSK_TURNED_FILE "/tmp/kiosk_turned_game"
// Holds "1" while the picture goes out as direct video, "0" otherwise. With direct_video=2 only this program knows.
#define KIOSK_DIRECT_FILE "/tmp/kiosk_direct_video"
// "1" while an HDMI screen answers, "0" otherwise.
#define KIOSK_HDMI_FILE "/tmp/kiosk_hdmi_screen"

// True while the game list is up: it reports problems itself, so MiSTer's own messages stay off it.
bool kiosk_hides_messages();
bool kiosk_bar_visible();
void kiosk_close_osd();
void kiosk_fb(bool enable);
void kiosk_start_button(int dev, int pressed);
void kiosk_poll();
// The command load_core. A game that somebody played has its scores saved first.
void kiosk_load_core(const char *path);
// "Reboot" in MiSTer's menu, pressed shortly: the menu core is loaded again, and a game list that somebody left opens.
void kiosk_reboot();
// For a game that the list started on an HDMI screen turned on its side: the core doesn't turn the picture.
void kiosk_keep_unturned(const char *mra);
// The status bits as the user saved them, without that change and without the flip of kiosk_flip.h.
void kiosk_status_to_save(char *status, int size);

#endif
