#include <stdio.h>
#include <string.h>
#include "kiosk_lock.h"
#include "kiosk_volume.h"

#define LOWEST   -6
#define HIGHEST  2

uint8_t kiosk_volume(const char *mra)
{
	if (!mra || !kiosk_locked()) return 0;      // with the lock off, games are started from MiSTer's own menu
	FILE *f = fopen(KIOSK_VOLUME_FILE, "r");
	if (!f) return 0;
	char path[1024] = {};
	int steps = 0;
	bool read = fgets(path, sizeof(path), f) && fscanf(f, "%d", &steps) == 1;
	fclose(f);
	path[strcspn(path, "\n")] = 0;
	if (!read || strcmp(path, mra) || steps < LOWEST || steps > HIGHEST) return 0;
	printf("Volume from the game list: %d steps\n", steps);
	return steps < 0 ? -steps : steps << 5;
}
