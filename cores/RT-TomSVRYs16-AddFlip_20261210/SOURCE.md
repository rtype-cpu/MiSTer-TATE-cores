# RT-TomSVRYs16-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRYs16-AddFlip_20261210.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6942
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: TomSVR
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip: scroll layers and sprites read mirrored via line buffer, no frame buffer (Paparazzi)
- Changed on: 2026-12-10
- `tree/`: exact built tree (ys16flip_src.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `ys16/hdl/jtys16_game.v`
- `ys16/hdl/jtys16_obj.v`
- `ys16/hdl/jtys16_scr.v`
- `ys16/hdl/jtys16_video.v`

Other changed files (no comment line added):

- `ys16/README.md`
- `ys16/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: the core is built inside https://github.com/jotego/jtcores at commit bfced64, as upstream builds it. Clone jtcores at that commit with its submodules, copy `tree/ys16` to `cores/ys16` there, then build as upstream: `jtcore ys16 -mister`. See `tree/docs/how_the_cores_are_built.md`. Quartus 17.0.2 was used.
