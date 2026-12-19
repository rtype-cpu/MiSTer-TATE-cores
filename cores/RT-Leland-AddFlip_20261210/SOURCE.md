# RT-Leland-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-Leland-AddFlip_20261210.rbf`.

- Upstream: https://github.com/meathax/meatsauce
- Upstream commit: 00383ea
- Upstream author: meathax (repo owner); Leland.sv header names shimian5
- Upstream licence, as stated there: none stated for the repository; the core's source files carry an SPDX GPL-3.0-or-later header
- Change: added flip (OSD Flip 180, CRT retimer reads its frame store backwards)
- Changed on: 2026-12-10
- `tree/`: exact built tree (asyflip_src.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Leland/Leland.sv`
- `Leland/rtl/video/leland_retimer.sv`

Licence text: `GPL-3.0.txt`, added here because the upstream repository has no licence file (the source file headers name this licence).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
