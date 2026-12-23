#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "kiosk_turned.h"

static bool starts(const char *text, const char *start)
{
	return !strncasecmp(text, start, strlen(start));
}

static bool has(const char *text, const char *part)
{
	return strcasestr(text, part) != 0;
}

// Copies one of the comma separated fields, without the spaces around it.
static bool field(const char *item, int index, char *out, int size)
{
	while (index--)
	{
		item = strchr(item, ',');
		if (!item) return false;
		item++;
	}

	while (*item == ' ') item++;
	int len = strcspn(item, ",");
	while (len && item[len - 1] == ' ') len--;
	if (len >= size) len = size - 1;
	memcpy(out, item, len);
	out[len] = 0;
	return true;
}

// "Vert", "Yes", "Auto": the picture may be turned for a screen that stands upright.
static bool turns_by_default(const char *label)
{
	return starts(label, "vert") || starts(label, "yes") || starts(label, "auto") || starts(label, "game")
		|| !strcasecmp(label, "on") || starts(label, "rotate (");
}

// "90 CW", "Rotate 270", "CCW (TATE)": turned by a named amount.
static bool turns_by_name(const char *label)
{
	return !starts(label, "no") && (has(label, "90") || has(label, "270") || has(label, "cw") || has(label, "clockwise"));
}

// "Horz", "No (Original)", "Off", "Native": the picture as the board draws it.
static bool unturned(const char *label)
{
	if (has(label, "flip") || has(label, "180")) return false;
	return starts(label, "hor") || !strcasecmp(label, "no") || starts(label, "no ") || starts(label, "no(") || starts(label, "off")
		|| starts(label, "normal") || starts(label, "native") || starts(label, "original");
}

// Options that say which way to turn, or that do something else.
static bool rotation_option(const char *name, const char *first_label)
{
	if (has(name, "cw") || has(name, "180") || has(name, "direction") || has(name, "controls") || starts(name, "crt")) return false;
	return has(name, "orientation") || has(name, "rotat") || starts(first_label, "rotate (");
}

// The first value whose label starts with this and names no direction or flip.
static int first(const char *item, const char *start)
{
	char label[64];
	for (int i = 0; field(item, i + 1, label, sizeof(label)); i++)
	{
		if (starts(label, start) && !has(label, "flip") && !turns_by_name(label)) return i;
	}
	return -1;
}

bool kiosk_ships_turned(const char *item)
{
	char text[64], label[64];
	if (!field(item, 0, text, sizeof(text)) || !field(item, 1, label, sizeof(label)) || !rotation_option(text, label)) return false;
	return turns_by_default(label) || turns_by_name(label);
}

int kiosk_other_orientation(const char *item, int value)
{
	char text[64], label[64];
	if (!field(item, 0, text, sizeof(text)) || !has(text, "orientation")) return -1;
	if (!field(item, value + 1, label, sizeof(label)) || !starts(label, "hor") || has(label, "flip")) return -1;
	return first(item, "vert");
}

int kiosk_unturned_value(const char *item, int value)
{
	char text[64], label[64];
	if (!field(item, 0, text, sizeof(text)) || !field(item, 1, label, sizeof(label)) || !rotation_option(text, label)) return -1;
	bool turned_as_shipped = kiosk_ships_turned(item);
	if (!field(item, value + 1, label, sizeof(label)) || has(label, "flip")) return -1;

	// "Native,90 CW,90 CCW,Horizontal": native is upright here.
	int horizontal = first(item, "hor");
	if (starts(label, "native") && horizontal >= 0) return horizontal;

	// Where a core ships unturned, a direction in the saved settings is how that game gets its picture right.
	if (!turns_by_default(label) && !(turned_as_shipped && turns_by_name(label))) return -1;
	for (int i = 0; field(item, i + 1, label, sizeof(label)); i++) if (unturned(label)) return i;
	return -1;
}
