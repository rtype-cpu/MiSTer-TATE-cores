#ifndef KIOSK_INPUT_H
#define KIOSK_INPUT_H

#include <stdint.h>
#include <linux/input.h>

// When somebody last used the controls in a game: milliseconds of CLOCK_MONOTONIC. The file is there from the start of the
// program on, so the game list can tell that this program writes it.
#define KIOSK_INPUT_FILE  "/tmp/kiosk_input"
// While this file exists the game is silent. The first use of the controls in a game removes it. The user's volume isn't touched.
#define KIOSK_SILENT_FILE "/tmp/kiosk_silent"

// skip_axes: a bit for each axis that moves by itself.
void kiosk_input_open(int dev, int fd, uint32_t skip_axes);
void kiosk_input_event(int dev, const struct input_event &ev);
// The four bytes of a mouse or a spinner that works as one.
void kiosk_input_mouse(int dev, const uint8_t *data);
void kiosk_input_poll();
bool kiosk_silent();
// Somebody has used the controls since this game started.
bool kiosk_input_used();

#endif
