#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "kiosk_flip.h"

#define TAG "<kiosk_flip>"

static struct { int lo, hi; uint32_t value; } flips[8];
static int flip_count = 0;
static char loaded[KIOSK_STATUS_SIZE];

static uint32_t get_bits(const char *status, int lo, int hi)
{
	uint32_t value = 0;
	for (int bit = lo; bit <= hi; bit++) value |= (uint32_t)((status[bit / 8] >> (bit % 8)) & 1) << (bit - lo);
	return value;
}

static void set_bits(char *status, int lo, int hi, uint32_t value)
{
	for (int bit = lo; bit <= hi; bit++)
	{
		char mask = 1 << (bit % 8);
		if ((value >> (bit - lo)) & 1) status[bit / 8] |= mask;
		else status[bit / 8] &= ~mask;
	}
}

bool kiosk_flip_set(const char *mra, char *status)
{
	// The setup script puts the tag right after the opening tag. The longest text before that is about 4 KB so far.
	static char start[0x10000];
	flip_count = 0;
	FILE *f = fopen(mra, "r");
	if (!f) return false;
	size_t size = fread(start, 1, sizeof(start) - 1, f);
	start[size] = 0;
	fclose(f);

	const char *p = size ? strstr(start, TAG) : NULL;
	if (!p) return false;
	p += strlen(TAG);
	memcpy(loaded, status, sizeof(loaded));
	int lo, hi, length;
	unsigned value;
	while (flip_count < 8 && sscanf(p, "%d-%d=%u%n", &lo, &hi, &value, &length) == 3)
	{
		if (lo < 0 || hi < lo || hi - lo > 31 || hi >= KIOSK_STATUS_SIZE * 8) break;
		flips[flip_count++] = { lo, hi, value };
		set_bits(status, lo, hi, value);
		printf("Flip: status bits %d-%d = %u\n", lo, hi, value);
		p += length;
		if (*p++ != '+') break;
	}
	return flip_count > 0;
}

void kiosk_flip_unset(char *status)
{
	for (int i = 0; i < flip_count; i++)
	{
		auto &f = flips[i];
		if (get_bits(status, f.lo, f.hi) == f.value) set_bits(status, f.lo, f.hi, get_bits(loaded, f.lo, f.hi));
	}
}
