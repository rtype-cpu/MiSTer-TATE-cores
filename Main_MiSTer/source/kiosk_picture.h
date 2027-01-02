#ifndef KIOSK_PICTURE_H
#define KIOSK_PICTURE_H

// The menu core draws noise until this program tells it to show the Linux framebuffer. After a game that took until the program
// had started again and the game list had asked for the picture. With this the framebuffer shows from the moment the menu core
// runs: it holds what the game list drew there while the game was on, or black.

// The size of the framebuffer in the menu core. The game list may draw behind a game once this file is there.
#define KIOSK_PICTURE_FILE "/tmp/kiosk_picture"

// Before a core is loaded: what has to be on the card is written now, not while the new core waits for this program.
void kiosk_picture_prepare(bool menu);
// The program is about to start again for this core, which has just been loaded.
void kiosk_picture_show(const char *core);
// True from the start of the program in the menu core until the game list takes the screen.
bool kiosk_picture_held();
// Holds it at power-on, when no program before this one did.
void kiosk_picture_hold(int ms);
// The status bits that go to the core: the picture stays on while it is held.
void kiosk_picture_status(char *status);
// The size this program wants for the framebuffer.
void kiosk_picture_size(int width, int height);
// It has it already: setting it again would clear the picture.
bool kiosk_picture_same(int width, int height);
void kiosk_picture_release();
void kiosk_picture_poll();

// The game list's page while the ROMs are copied. The list writes "crt" or "hdmi" here before it starts a game, or "none" when it
// has no page to show; "large" after it for a game that is sure to take long, whose page then shows at once. The new program writes
// two percentages in its place, also when it doesn't show the page, so that the list knows that the game is on its way: how much
// of the MRA's files is read, and how much of the ROM is sent to the core. A ROM with an address in the MRA is only read. It
// removes the file once the game is on the screen.
#define KIOSK_LOADING_FILE "/tmp/kiosk_loading"

// From ProgressMessage. Shows the picture unless the rest won't take long enough to be worth it.
void kiosk_loading(const char *title, int current, int max);
// While the program runs. The page stays until the game draws something, or somebody holds Start (leave).
void kiosk_loading_poll(bool leave);
// True while the program starts with the lock on. Not every note of MiSTer's belongs on the way into a game.
bool kiosk_loading_starts();
// The scaler belongs to the page: its mode has to stay.
bool kiosk_loading_holds();
// Before the scaler gets any mode: a CRT that has the page goes back to the core's own picture first.
void kiosk_loading_new_mode();
// The same before a core is loaded or the MiSTer restarts. True when a CRT had the page.
bool kiosk_loading_off();
// After that, when there was no core to load and the game goes on: the scaler gets the mode from before the page.
void kiosk_loading_stays();

#endif
