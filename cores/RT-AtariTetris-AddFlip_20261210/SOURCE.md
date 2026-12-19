# RT-AtariTetris-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-AtariTetris-AddFlip_20261210.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-ATetris_MiSTer
- Upstream commit: e40df87
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip (OSD Flip 180, mirrored playfield fetch counters)
- Changed on: 2026-12-10
- `tree/`: exact built tree (tetflip_src.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `atetris/Arcade-AtariTetris.sv`
- `atetris/rtl/FPGA_ATetris.v`

Licence text: `GPL-3.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
