# RT-TaitoB_20270101.rbf: source

Complete source of the modified MiSTer core file `RT-TaitoB_20270101.rbf`.

- Upstream: https://github.com/Mezzow/Arcade-TaitoB_MiSTer
- Upstream commit: a221321a1babe479f167f4ea42050045a9f95579
- Upstream author: Mezzow (repo owner)
- Upstream licence, as stated there: GPL-2.0 (LICENSE file), with parts under GPL-3.0 (fx68k, jt12, jt6295), listed in the upstream README. The core as a whole is under GPL-3.0
- Change: a DDR3 write that has started is always finished before a reset takes effect. Without it a reset could leave the sprites, and later games, black until the MiSTer is restarted. The menu gets the DIP Switches page, and swapped DIP defaults in the .mra files are corrected. Not a flip
- Changed on: 2026-12-31 and 2027-01-01
- `RT-TaitoB_20270101-source.tar.gz`: upstream commit a221321 with changes.diff, without the upstream core file in `releases/` and without `rtl/jt12/doc`, `rtl/jt12/out`, `rtl/jt12/sgdk/test/out`, `rtl/jt12/ver/gym` and `rtl/jt12/jt49/ver/model/tnzso16.bin` (none of them is used by the build)
- `changes.diff`: the change against the upstream commit

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-TaitoB.sv`
- `rtl/tc0180vcu_fb.sv`
- `sys/f2sdram_safe_terminator.sv` (the current version of Template_MiSTer)

Other changed file: `Arcade-TaitoB.qsf`, SEED 3, which meets timing in all four corners. 11 files in `releases/` have corrected DIP defaults.

`mra/` has the four vertical games. They are the author's files with the core's name changed and, in all but Ryu Jin, the DIP defaults corrected. ROMs are not included.

Licence texts: `LICENSE` (from upstream) and `GPL-3.0.txt`. The change is released under the same licence.

Build: open the Quartus project in the source archive (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
