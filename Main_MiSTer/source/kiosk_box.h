#ifndef KIOSK_BOX_H
#define KIOSK_BOX_H

// The box over a running game, in the look of TATE Arcade's loading page, upright on the screen that the list is drawn for.
void kiosk_box_open();
// share: how full the bar is, 0 to 1. Without a second text there is no bar and the first is in the middle.
void kiosk_box_draw(const char *text, const char *below = 0, float share = 0);

#endif
