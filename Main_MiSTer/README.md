# MiSTer_kiosk: the MiSTer program TATE Arcade runs

`MiSTer_kiosk` is a modified version of the MiSTer main program,
[Main_MiSTer](https://github.com/MiSTer-devel/Main_MiSTer). TATE Arcade, the front end of the
[MiSTer-TATE](https://github.com/rtype-cpu/MiSTer-TATE) script, runs it in place of MiSTer's own. It is under the GNU
General Public License, version 3, like the original (`source/LICENSE`).

- Based on Main_MiSTer commit `161b4ef94d3ec1ce48c3ea1af2b44683ab81b256` (2026-12-22)
- Modified on 2026-12-23, 2026-12-24, 2026-12-25, 2026-12-28, 2026-12-29 and 2027-01-02
- `source/`: the complete source, without the original's `releases` folder of ready-made programs
- `changes.diff`: the changes against that commit

## What was changed

| File | Change |
|---|---|
| `kiosk.cpp`, `kiosk.h` | new: the bar while Start is held, the `kiosk_fb` command, games left unrotated on an HDMI screen, notes of whether direct video is used and whether an HDMI screen answers, the scores of a game somebody played saved before `load_core` starts another |
| `kiosk_lock.cpp`, `kiosk_lock.h` | new: the menu lock, and when it opens by itself |
| `kiosk_box.cpp`, `kiosk_box.h` | new: the box with that bar, and the one while scores are saved, in the look of TATE Arcade, upright on the screen the list is drawn for; its letters are of Press Start 2P, licence in `KIOSK_FONT_LICENSE.txt` |
| `osd.cpp`, `osd.h` | sends such a box to the core, turned as `kiosk_box.cpp` asks |
| `kiosk_turned.cpp`, `kiosk_turned.h` | new: which value of a core's rotation option leaves the picture unrotated |
| `kiosk_flip.cpp`, `kiosk_flip.h` | new: the core options that turn a game's picture, named in the MRA by `<kiosk_flip>` |
| `kiosk_input.cpp`, `kiosk_input.h` | new: when the controls were last used in a game, for the attract mode of TATE Arcade; a game kept silent until then |
| `kiosk_coin.cpp`, `kiosk_coin.h` | new: Start puts a coin in first, while `/tmp/kiosk_start_coin` exists |
| `kiosk_volume.cpp`, `kiosk_volume.h` | new: how much quieter or louder the game list wants the game it starts, from `/tmp/kiosk_volume` |
| `kiosk_picture.cpp`, `kiosk_picture.h` | new: the picture of the game list, or black, shows from the moment the menu core runs, instead of its noise; what has to be on the card is written before a core is loaded; the list's loading page shows while a game's ROMs are copied, on a CRT by way of the scaler at 15 kHz |
| `kiosk_start.cpp`, `kiosk_start.h` | new: at the first start after power-on, the "starting" page that Install drew shows instead of the menu core's noise, and the game list is started right away, without waiting for the network |
| `menu.cpp` | the menu stays closed while the lock is on; *Reboot* in it opens a game list again that somebody left; MiSTer's messages stay off the game list, and its loading box off a game that starts: `kiosk_picture.cpp` gets its progress |
| `user_io.cpp` | calls `kiosk_start.cpp` in the menu core; after a core's settings are loaded, the rotation option is set for such a game, and the options an MRA names in `<kiosk_flip>`; saved settings keep the user's values; the status bit that shows the framebuffer stays on while its picture is held; a core loaded again with Win+Shift and the reset button comes after a CRT has left the loading page; no note of the keyboard mode over a game that starts |
| `input.cpp` | the menu button does nothing while the lock is on; Start is watched; `kiosk_fb` in `/dev/MiSTer_cmd`; every use of the controls is passed to `kiosk_input.cpp`; the buttons go through `kiosk_coin.cpp` on their way to the game; `load_core` goes through `kiosk.cpp` |
| `support/arcade/mra_loader.cpp`, `support/arcade/mra_loader.h` | tells whether a game has a save file |
| `fpga_io.cpp` | calls `kiosk_picture.cpp` before a core is loaded or the MiSTer restarts, and when a core has been loaded |
| `video.cpp`, `video.h` | the framebuffer stays on and keeps its picture while `kiosk_picture.cpp` holds it; another output size for a while; tells whether an HDMI screen answered when MiSTer read its data; the game list or a script stays on the screen, in its own size, when an HDMI screen comes back; a new framebuffer size set while one before it is still on its way isn't left out |
| `audio.cpp`, `audio.h` | no sound while a game is kept silent; the game list's volume for a game counts as long as the user has set none for it; the volumes the user set stay as they are |

The lock is off while the file `/tmp/kiosk_unlock` exists. When somebody left the game list for MiSTer's menu, the file holds the
word `left`: *Reboot* in that menu, pressed shortly, then puts the lock back on and the list opens again, provided that it still
runs. Every other way to load the menu core leaves MiSTer's menu open, and so does *Reboot* when the file holds anything else.

The lock also goes off, and MiSTer's menu opens, when the game list
hasn't asked for the screen 90 seconds after the menu core was loaded. A list that comes later gets the screen and the lock
back, unless somebody has used the controls in the menu by then. A list that has the screen shows that it runs by writing
something new into `/tmp/kiosk_alive` every few seconds. When nothing new comes for 60 seconds, the lock goes off until the
next restart. A list that doesn't write that file isn't watched.

The rotation option is only touched for the game named in
`/tmp/kiosk_turned_game`, which TATE Arcade writes when it runs on an HDMI screen turned on its side, and only when the
picture isn't sent as direct video at that moment. `/tmp/kiosk_direct_video` holds `1` while it is and `0` while it isn't:
with `direct_video=2` TATE Arcade draws its list by it. `/tmp/kiosk_hdmi_screen` holds `1` while an HDMI screen answers:
when `MiSTer.ini` doesn't tell whether the screen is a CRT, TATE Arcade then names the game with a second line, the
`osd_rotate` to use when `MiSTer.ini` has none, and the game stays unrotated unless `vga_scaler=1`. The time the
controls were last used in a game goes to `/tmp/kiosk_input`, and a game is silent while `/tmp/kiosk_silent` exists.
While `/tmp/kiosk_start_coin` exists, a press of Start puts a coin in for 0.1 seconds, in the arcade games the list starts. Start follows 0.3, 1
and 3 seconds later: some games aren't ready for it sooner. The later ones are left out once the player does something. The
buttons are found by their names in the core's or the MRA's list. The second player's Start puts one coin in too, and another when it is pressed again. The file can name
games that take another number of coins, or fewer presses of Start: a set name, the coins, the presses.
`/tmp/kiosk_volume` names the game the list starts, and on a second line the steps of 6 dB that bring it to the loudness of
the others, from -6 to 2. They take the place of the core volume, unless the user has set one for this game, and are never
saved. A user who sets such a game back to normal keeps it: its `_volume.cfg` then holds 8, which MiSTer's own program reads
as 0. A game's `_volume.cfg` is only written when the game's own volume was changed, not with the global volume. A core
without the volume boost plays a game that should be louder as it is.
Every other file is as in the original.

## How to build

With the Arm GNU toolchain 10.2-2020.11 (`arm-none-linux-gnueabihf`) in the PATH, run in `source/`:

    make

The result is `bin/MiSTer`; the release holds it as `vertical_menus/tate_arcade/MiSTer_kiosk`. The build puts its date and
time into the program, so the checksum differs from build to build. To get the released file itself, set both to the ones of
its build: `VDATE` comes from the `date` command (`270102`), and the compiler takes its time from
`SOURCE_DATE_EPOCH=1798861860` (2027-01-02 03:51:00 UTC). The released file's sha256:

    365d87a127e99e1dbbb71796a891a02a1d7e7abcdc3746286aa5fc9d0234f5d1

It is part of TATE Arcade from the version after MiSTer-TATE 1.10.3 on. The program of 1.10.3 has the source of commit
[1b711ec](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/1b711ec/Main_MiSTer), the one of 1.9.2 to 1.10.2 has the source of commit
[2d25f3f](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/2d25f3f/Main_MiSTer), the one of 1.9.0 and 1.9.1 has the source of commit
[961c64e](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/961c64e/Main_MiSTer), the one of 1.8.2 has the source of commit
[5a9f497](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/5a9f497/Main_MiSTer), the one of 1.8.0 and 1.8.1 has the source of commit
[b30f448](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/b30f448/Main_MiSTer), the one of 1.7.0 has the source of commit
[7955363](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/7955363/Main_MiSTer), the one of 1.4.0 to 1.6.0 that of commit
[1015b2d](https://github.com/rtype-cpu/MiSTer-TATE-cores/tree/1015b2d/Main_MiSTer).
