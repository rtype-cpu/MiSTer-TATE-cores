#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/ioctl.h>
#include "joymapping.h"
#include "user_io.h"
#include "audio.h"
#include "kiosk_input.h"
#include "kiosk_lock.h"

#define AXES           24        // up to the last hat
#define MOVED          4         // an axis counts when it moves by a quarter of its range: more than drift and noise
#define TURNED         8         // steps in one direction that count for a spinner, a trackball or a mouse
#define TURN_MS        1000      // within this time
#define HOLD_MS        600000    // something held down counts this long, so that a stuck button doesn't count for ever
#define WRITE_MS       500
#define SILENT_MS      500

struct axis_t { int low, high, last; bool pushed; };
struct device_t
{
	axis_t axis[AXES];
	uint8_t keys[KEY_CNT / 8];
	uint8_t mouse_buttons;
	int turned[REL_CNT];
	int64_t turn_end;
};

static device_t devices[NUMDEV];
static int64_t last_use = 0;       // the time for the file
static int64_t last_event = 0;     // without the time that something is only held
static int64_t written = 0;
static int64_t write_next = 0;
static int64_t silent_next = 0;
static bool silent = false;

static int64_t now_ms()
{
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return (int64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

// Axes that a stick or a hat brings back to the middle by itself.
static bool is_centered(int code)
{
	return code == ABS_X || code == ABS_Y || code == ABS_RX || code == ABS_RY || code >= ABS_HAT0X;
}

static void write_time(int64_t now)
{
	if (now < write_next || (write_next && last_use == written)) return;
	write_next = now + WRITE_MS;
	int fd = open(KIOSK_INPUT_FILE, O_WRONLY | O_CREAT | O_CLOEXEC, 0644);
	if (fd < 0) return;
	char line[24];
	int len = snprintf(line, sizeof(line), "%015lld\n", (long long)last_use);
	// Always the same length and never emptied first: a reader sees the old time or the new one.
	if (!last_use || pwrite(fd, line, len, 0) == len) written = last_use;
	close(fd);
}

static void used()
{
	if (is_menu())
	{
		kiosk_lock_used();
		return;
	}
	last_use = last_event = now_ms();
	write_time(last_use);
	if (silent || kiosk_silent())
	{
		unlink(KIOSK_SILENT_FILE);
		silent = false;
		send_volume();
	}
}

static bool is_held()
{
	static const uint8_t none[sizeof(devices[0].keys)] = {};
	for (const auto &device : devices)
	{
		if (device.mouse_buttons || memcmp(device.keys, none, sizeof(none))) return true;
		for (const auto &axis : device.axis) if (axis.pushed) return true;
	}
	return false;
}

void kiosk_input_open(int dev, int fd, uint32_t skip_axes)
{
	device_t &device = devices[dev];
	device = {};
	if (fd < 0) return;
	for (int code = 0; code < AXES; code++)
	{
		struct input_absinfo info = {};
		if ((skip_axes >> code & 1) || ioctl(fd, EVIOCGABS(code), &info) < 0) continue;
		device.axis[code] = { info.minimum, info.maximum, info.value, false };
	}
}

static void moved(int code, axis_t &axis, int value)
{
	int64_t range = (int64_t)axis.high - axis.low;
	if (range <= 0 || llabs((int64_t)value - axis.last) * MOVED < range) return;
	axis.last = value;
	axis.pushed = is_centered(code) && llabs(2 * ((int64_t)value - axis.low) - range) * MOVED > 2 * range;
	used();
}

static void turned(device_t &device, int code, int steps)
{
	int64_t now = now_ms();
	if (now >= device.turn_end)
	{
		memset(device.turned, 0, sizeof(device.turned));
		device.turn_end = now + TURN_MS;
	}
	device.turned[code] += steps;
	if (abs(device.turned[code]) < TURNED) return;
	device.turn_end = 0;
	used();
}

void kiosk_input_event(int dev, const struct input_event &ev)
{
	device_t &device = devices[dev];
	if (ev.type == EV_KEY && ev.code < KEY_CNT && ev.value != 2)       // 2: a keyboard repeats a key
	{
		uint8_t bit = 1 << (ev.code % 8);
		if (ev.value) device.keys[ev.code / 8] |= bit;
		else device.keys[ev.code / 8] &= ~bit;
		used();
	}
	else if (ev.type == EV_ABS && ev.code < AXES) moved(ev.code, device.axis[ev.code], ev.value);
	else if (ev.type == EV_REL && ev.code < REL_CNT) turned(device, ev.code, ev.value);
}

void kiosk_input_mouse(int dev, const uint8_t *data)
{
	device_t &device = devices[dev];
	uint8_t buttons = data[0] & 7;
	if (buttons != device.mouse_buttons)
	{
		device.mouse_buttons = buttons;
		used();
	}
	turned(device, REL_X, ((data[0] & 0x10) ? -256 : 0) | data[1]);
	turned(device, REL_Y, ((data[0] & 0x20) ? -256 : 0) | data[2]);
	turned(device, REL_WHEEL, (int8_t)data[3]);
}

bool kiosk_silent()
{
	int64_t now = now_ms();
	if (now >= silent_next)
	{
		silent_next = now + SILENT_MS;
		silent = access(KIOSK_SILENT_FILE, F_OK) == 0;
	}
	return silent;
}

bool kiosk_input_used() { return last_event != 0; }

void kiosk_input_poll()
{
	int64_t now = now_ms();
	if (last_event && now - last_event < HOLD_MS && is_held()) last_use = now;
	write_time(now);
	bool was = silent;
	if (kiosk_silent() != was) send_volume();
}
