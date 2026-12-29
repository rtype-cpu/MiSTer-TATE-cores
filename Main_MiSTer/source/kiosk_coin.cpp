#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hardware.h"
#include "input.h"
#include "user_io.h"
#include "support.h"
#include "kiosk_lock.h"
#include "kiosk_coin.h"

#define COIN_MS     100      // how long a coin is in the slot
#define GAP_MS      300      // from there until the next coin or Start: the game has to count it
#define START_MS    200      // how long Start is pressed: Combat Hawk misses 0.12 seconds
#define QUIET_MS    5000     // a button that is Start and something else puts a coin in only when nobody has played for this long
#define DIRECTIONS  4        // the core's own buttons come after these in a mask

// When Start is pressed, from its first press on. Some games change to another screen after the coin and don't look at Start until
// it is there. Once the player does something else, the later ones are left out.
// The file names the games with a screen to pick something on, where a later one would pick for the player.
static const unsigned long start_at[] = { 0, 700, 2700 };
#define STARTS      ((int)(sizeof(start_at) / sizeof(start_at[0])))

enum step_t { IDLE, WAIT, COIN, GAP, START };
struct player_t
{
	step_t step;
	int coins, starts;           // still to come, and done
	uint32_t before, start;
	bool again;                  // the player pressed Start once more: that one goes to the game as it is
	unsigned long end;
};

static player_t players[NUMPLAYERS];
static uint32_t coin = 0, start_1 = 0, start_2 = 0, start_too = 0;
static int coins_each = 0, starts_each = STARTS;
static unsigned long slot_free = 0;      // one slot for all: two coins at once would count as one
static unsigned long quiet = 0;

static bool is_one_of(const char *name, const char *const *names)
{
	for (; *names; names++) if (!strcmp(name, *names)) return true;
	return false;
}

static void find_buttons()
{
	static const char *const coins[] = { "coin", "coin1", "coin1p", "coinp1", "p1coin", "1pcoin", "coina", "coinl", "coinleft", NULL };
	static const char *const first[] = { "start", "start1", "start1p", "startp1", "p1start", "p1starta", "1pstart", "1player", "p1", NULL };
	static const char *const second[] = { "start2", "start2p", "startp2", "p2start", "p2startb", "2pstart", "2player", "p2", NULL };

	const char *p = get_buttons(0);
	for (uint32_t bit = 1u << DIRECTIONS; p && *p && bit; bit <<= 1)
	{
		char name[32] = {};
		int len = 0;
		for (; *p && *p != ',' && *p != ';'; p++)
		{
			if (!strchr(" ()", *p) && len < (int)sizeof(name) - 1) name[len++] = (*p >= 'A' && *p <= 'Z') ? *p + 32 : *p;
		}
		if (is_one_of(name, coins)) { if (!coin) coin = bit; }
		else if (is_one_of(name, first)) start_1 |= bit;
		else if (is_one_of(name, second)) start_2 |= bit;
		else if (strstr(name, "start") && !strstr(name, "restart")) start_too |= bit;
		if (*p != ',') break;
		p++;
	}
}

// "set name", coins (0: leave this game alone) and how often Start is pressed at most, for each game that differs.
static void read_game()
{
	FILE *f = fopen(KIOSK_COIN_FILE, "r");
	if (!f) return;
	coins_each = 1;
	int coins, starts;
	char line[128], game[64];
	while (fgets(line, sizeof(line), f))
	{
		int found = sscanf(line, "%63s %d %d", game, &coins, &starts);
		if (found < 2 || strcasecmp(game, user_io_get_core_name())) continue;
		coins_each = coins;
		if (found == 3 && starts > 0 && starts < STARTS) starts_each = starts;
	}
	fclose(f);
}

static void begin(player_t &player, uint32_t pressed)
{
	uint32_t start = pressed & (start_1 | start_2 | (CheckTimer(quiet) ? start_too : 0));
	if (!start) return;
	player.start = start & -start;
	player.coins = coins_each;
	player.starts = 0;
	player.again = false;
	player.step = WAIT;
}

static uint32_t next(player_t &player, int number, uint32_t mask, uint32_t pressed)
{
	if (player.step == START && pressed)
	{
		// A game for two that play in turns can take a coin from each: the second player's Start puts the other one in when it is pressed again.
		if ((pressed & ~player.start) || number || (player.start & start_2))
		{
			player.step = IDLE;
			begin(player, pressed);
			if (player.step == IDLE) return mask;
		}
		else player.again = true;
	}
	if (!player.again) mask &= ~player.start;
	switch (player.step)
	{
	case WAIT:
		if (!CheckTimer(slot_free)) break;
		player.step = COIN;
		player.end = GetTimer(COIN_MS);
		slot_free = GetTimer(COIN_MS + GAP_MS);
		// fall through
	case COIN:
		if (!CheckTimer(player.end)) return mask | coin;
		player.step = GAP;
		player.end = GetTimer(GAP_MS);
		slot_free = player.end;
		break;
	case GAP:
		if (!CheckTimer(player.end)) break;
		if (--player.coins > 0)
		{
			player.step = WAIT;
			break;
		}
		player.step = START;
		player.end = GetTimer(0);         // the first Start
		// fall through
	case START:
		if (!CheckTimer(player.end + start_at[player.starts])) break;
		if (!CheckTimer(player.end + start_at[player.starts] + START_MS)) return mask | player.start;
		if (++player.starts >= starts_each) player.step = IDLE;
		break;
	default:
		break;
	}
	return mask;
}

uint32_t kiosk_coin(int number, uint32_t mask)
{
	static bool known = false;
	if (!known)
	{
		if (!mask) return mask;        // the names of the buttons are there by the time one is pressed
		known = true;
		if (is_arcade() && kiosk_locked()) read_game();      // with the lock off, games are started from MiSTer's own menu
		if (coins_each > 0) find_buttons();
	}
	if (coins_each <= 0 || !coin) return mask;

	player_t &player = players[number];
	uint32_t pressed = mask & ~player.before;
	player.before = mask;
	if (user_io_osd_is_visible())
	{
		player.step = IDLE;
		return mask;
	}
	if (player.step == IDLE && pressed) begin(player, pressed);
	if (mask) quiet = GetTimer(QUIET_MS);
	return player.step == IDLE ? mask : next(player, number, mask, pressed);
}
