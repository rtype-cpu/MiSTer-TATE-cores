#ifndef KIOSK_TURNED_H
#define KIOSK_TURNED_H

// item: an option of a core as its menu names it, "Orientation,Vert,Horz". value: what is selected now.

// The value that leaves the game's picture as the board draws it, or -1 when nothing has to change.
int kiosk_unturned_value(const char *item, int value);
// The option turns the picture unless the user changed it.
bool kiosk_ships_turned(const char *item);
// Some cores name the screen instead of the picture, so "Horizontal" turns it: the value for a vertical screen, or -1.
int kiosk_other_orientation(const char *item, int value);

#endif
