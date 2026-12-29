#ifndef KIOSK_LOCK_H
#define KIOSK_LOCK_H

// While it exists, MiSTer's own menu is open to everybody. This program makes it too, when the game list has to be given up.
#define KIOSK_UNLOCK_FILE "/tmp/kiosk_unlock"
// Its whole content when somebody left the game list for MiSTer's menu and the list still runs, to be opened again.
#define KIOSK_LEFT "left"
// The game list writes something new into it all the time. A list that never makes it isn't watched for hanging.
#define KIOSK_ALIVE_FILE "/tmp/kiosk_alive"

bool kiosk_locked();
// The game list takes the screen or gives it back.
void kiosk_lock_list(bool shown);
// Somebody used the controls in the menu core.
void kiosk_lock_used();
void kiosk_lock_poll();
// Puts the lock back on after somebody left the list. False, and nothing changes, when the menu is open for any other reason
// or the list shows no sign of life: nothing would take the screen then.
bool kiosk_lock_again();

#endif
