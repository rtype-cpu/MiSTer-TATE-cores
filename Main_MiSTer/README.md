# MiSTer_kiosk: the MiSTer program TATE Arcade runs

`MiSTer_kiosk` is a modified version of the MiSTer main program,
[Main_MiSTer](https://github.com/MiSTer-devel/Main_MiSTer). TATE Arcade, the front end of the
[MiSTer-TATE](https://github.com/rtype-cpu/MiSTer-TATE) script, runs it in place of MiSTer's own. It is under the GNU
General Public License, version 3, like the original (`source/LICENSE`).

- Based on Main_MiSTer commit `161b4ef94d3ec1ce48c3ea1af2b44683ab81b256` (2026-12-22)
- Modified on 2026-12-23
- `source/`: the complete source, without the original's `releases` folder of ready-made programs
- `changes.diff`: the changes against that commit

## What was changed

| File | Change |
|---|---|
| `kiosk.cpp`, `kiosk.h` | new: the menu lock, the bar while Start is held, the `kiosk_fb` command |
| `menu.cpp` | the menu stays closed while the lock is on; MiSTer's messages stay off the game list |
| `input.cpp` | the menu button does nothing while the lock is on; Start is watched; `kiosk_fb` in `/dev/MiSTer_cmd` |

The lock is off while the file `/tmp/kiosk_unlock` exists. Every other file is as in the original.

## How to build

With the Arm GNU toolchain 10.2-2020.11 (`arm-none-linux-gnueabihf`) in the PATH, run in `source/`:

    make

The result is `bin/MiSTer`; the release holds it as `vertical_menus/tate_arcade/MiSTer_kiosk`. The build puts its date and
time into the program, so the checksum differs from build to build. A build dated 2026-12-23 differs from the released
file only in that time. The released file's sha256:

    8d8b049c59e08bbfa941b2eb7c0282e4072f72e1328d77c63a714e49170cbeba
