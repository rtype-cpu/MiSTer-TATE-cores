# RT-Scramble-Shade_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-Scramble-Shade_20261213.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Scramble_MiSTer
- Upstream commit: 52b7b50
- Upstream author: MikeJ (fpgaarcade.com) core; MiSTer port by Sorgelig
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: background shading follows the core's own Flip Vertical (15 added, 2 removed)
- Changed on: 2026-12-13
- `tree/`: upstream commit 52b7b50; final.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/scramble_video.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
