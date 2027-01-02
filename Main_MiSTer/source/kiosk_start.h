#ifndef KIOSK_START_H
#define KIOSK_START_H

// Power-on. The FPGA has the menu core, which draws noise, long before Linux gets to user-startup.sh: that comes last, after the
// network and the services. This program is there early, so it shows the game list's "starting" page and starts the list itself.

// Made here at the first start of this program after power-on. arcade_open.py makes it too when it starts the list itself.
#define KIOSK_STARTED_FILE "/tmp/kiosk_started"

// The menu core's settings are read and its video is set up. Does nothing after the first start.
void kiosk_start();
// Draws the page, for the worker that sets the framebuffer's size. Nothing when the page isn't up.
void kiosk_start_page();
// The page goes and no game list follows: Linux gets its console back.
void kiosk_start_over();

#endif
