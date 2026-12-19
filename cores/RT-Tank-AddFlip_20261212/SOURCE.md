# RT-Tank-AddFlip_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-Tank-AddFlip_20261212.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Tank_MiSTer
- Upstream commit: 7a29460
- Upstream author: RetroShrimp (NOTICE.md)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip: field store read backwards, one field late (OSD Flip 180 (added))
- Changed on: 2026-12-12
- `tree/`: upstream commit 7a29460; tank_addflip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-Tank.sv`
- `rtl/addflip180.sv`

Other changed files (no comment line added):

- `files.qip`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
