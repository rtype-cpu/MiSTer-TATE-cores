# RT-DataEastLiberation-BW_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-DataEastLiberation-BW_20261211.rbf`.

- Upstream: https://github.com/meathax/meatsauce
- Upstream commit: 00383ea96e
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: meathax (repo owner)
- Upstream licence, as stated there: none stated for the repository; the core's source files carry an SPDX GPL-2.0-or-later header
- Change: B-Wings cocktail flip bit XOR the OSD Flip Screen (board); includes the Liberation changes
- Changed on: 2026-12-11
- `tree/`: exact built tree (src_bwflipccw.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-DataEastLiberation.sv`
- `rtl/liberation_core.sv`
- `rtl/video/video.sv`
- `rtl/bwing/bwing_core.sv`
- `rtl/bwing/bwing_video.sv`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file (the source file headers name this licence).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
