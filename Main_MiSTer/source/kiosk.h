#ifndef KIOSK_H
#define KIOSK_H

#define KIOSK_UNLOCK_FILE "/tmp/kiosk_unlock"

bool kiosk_locked();
// True while the game list is up: it reports problems itself, so MiSTer's own messages stay off it.
bool kiosk_hides_messages();
bool kiosk_bar_visible();
void kiosk_close_osd();
void kiosk_fb(bool enable);
void kiosk_start_button(int dev, int pressed);
void kiosk_poll();

#endif
