#ifndef KIOSK_COIN_H
#define KIOSK_COIN_H

#include <stdint.h>

// While this file exists, Start puts a coin in first, in the games the list starts. The list writes it. Each line: a game's set name,
// how many coins its Start puts in (0 for none) and, if it differs, how often Start is pressed. A game that isn't in it gets one coin.
#define KIOSK_COIN_FILE "/tmp/kiosk_start_coin"

// The buttons of a player as they go to the game. mask: as they are pressed.
uint32_t kiosk_coin(int player, uint32_t mask);

#endif
