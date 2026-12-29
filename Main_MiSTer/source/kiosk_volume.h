#ifndef KIOSK_VOLUME_H
#define KIOSK_VOLUME_H

#include <stdint.h>

// The game that the list starts, and in a second line how much louder it has to be to match the others: steps of 6 dB, from -6 to 2.
#define KIOSK_VOLUME_FILE "/tmp/kiosk_volume"

// That as a core volume of audio.cpp. 0: nothing to change, or the list didn't start this game.
uint8_t kiosk_volume(const char *mra);

#endif
