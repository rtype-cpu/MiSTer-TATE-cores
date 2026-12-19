# RT-MrJong-HAdjust_20261209.rbf: source

Complete source of the modified MiSTer core file `RT-MrJong-HAdjust_20261209.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-MrJong_MiSTer
- Upstream commit: d99e9c7
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: added OSD Flip Screen and Flip H Adjust: 180 flip in the video renderer and an offset for the flipped picture
- Changed on: 2026-12-09
- `tree/`: upstream commit d99e9c7; mrjong-flip-hadjust.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-MrJong.sv`
- `rtl/core.v`
- `rtl/video/video.v`

Other changed files (no comment line added):

- `Arcade-MrJong.qsf`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
