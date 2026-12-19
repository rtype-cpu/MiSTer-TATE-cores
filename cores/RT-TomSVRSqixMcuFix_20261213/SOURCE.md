# RT-TomSVRSqixMcuFix_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRSqixMcuFix_20261213.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6
- Upstream author: TomSVR; MCU module by jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: board flip latch implemented + MCU bit-write fix (6 lines from upstream jtcores)
- Changed on: 2026-12-13
- `tree/`: upstream commit 1a7b8c6; sqflip-sqix.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `sqix/hdl/jtsqix_game.v`
- `sqix/hdl/jtsqix_main.v`
- `sqix/hdl/jtsqix_video.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
