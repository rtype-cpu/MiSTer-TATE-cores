#ifndef KIOSK_FLIP_H
#define KIOSK_FLIP_H

#define KIOSK_STATUS_SIZE 16

// The game list names the option that turns a game's picture in the MRA it makes, near its start:
// <kiosk_flip>lo-hi=value</kiosk_flip>, the bits of the core's status word; several are joined with +.

// Sets them in the status that was just loaded. False: this MRA names none.
bool kiosk_flip_set(const char *mra, char *status);
// Gives those bits their loaded values back in a status that is saved. An option that the user changed since stays.
void kiosk_flip_unset(char *status);

#endif
