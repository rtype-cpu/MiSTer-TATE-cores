# RT-FixEight_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-FixEight_20261212.rbf`.

- Upstream: https://github.com/TheJesusFish/Arcade-FixEight_MiSTer
- Upstream commit: e7e4604
- Upstream author: TheJesusFish (repo owner)
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: EEPROM (test-menu settings incl. screen reverse) saved in NVRAM + reversed text position fix
- Changed on: 2026-12-12
- `tree/`: upstream commit e7e4604; f8nvh5.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-FixEight.sv`
- `rtl/fixeight/fixeight_clock_enables.sv`
- `rtl/fixeight/fixeight_core.sv`
- `rtl/fixeight/fixeight_eeprom.sv`
- `rtl/fixeight/fixeight_eeprom_nvram.sv`
- `rtl/fixeight/fixeight_game.sv`
- `rtl/fixeight/fixeight_game_instance.vh`
- `rtl/fixeight/fixeight_highscore.sv`
- `rtl/fixeight/fixeight_sound.sv`
- `rtl/fixeight/fixeight_text.sv`
- `rtl/modules/jtframe/hdl/jtframe_board.v`
- `rtl/modules/jtframe/hdl/jtframe_board_sdram.v`

Other changed files (no comment line added):

- `releases/FixEight.mra`
- `releases/alternatives/FixEight (Europe, Taito license).mra`
- `releases/alternatives/FixEight (Hong Kong).mra`
- `releases/alternatives/FixEight (Hong Kong, Taito license).mra`
- `releases/alternatives/FixEight (Korea).mra`
- `releases/alternatives/FixEight (Korea, Taito license).mra`
- `releases/alternatives/FixEight (Southeast Asia).mra`
- `releases/alternatives/FixEight (Southeast Asia, Taito license).mra`
- `releases/alternatives/FixEight (Taiwan).mra`
- `releases/alternatives/FixEight (Taiwan, Taito license).mra`
- `releases/alternatives/FixEight (USA).mra`
- `releases/alternatives/FixEight (USA, Taito license).mra`
- `releases/alternatives/FixEight - Jigoku no Eiyuu Densetsu (Japan).mra`
- `releases/alternatives/FixEight - Jigoku no Eiyuu Densetsu (Japan, Taito license).mra`
- `rtl/fixeight/fixeight.qip`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
