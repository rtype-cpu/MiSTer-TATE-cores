# RT-TomSVRGumbo-AddFlip_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRGumbo-AddFlip_20261212.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6
- Upstream author: TomSVR
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip: tile line and line buffer read mirrored, no buffer (11 added, 4 removed)
- Changed on: 2026-12-12
- `tree/`: upstream commit 1a7b8c6; tomsvr_gumbo_addflip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `gumbo/hdl/jtgumbo_game.v`
- `gumbo/hdl/jtgumbo_tile.v`
- `gumbo/hdl/jtgumbo_video.v`

Other changed files (no comment line added):

- `gumbo/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: the core is built inside https://github.com/jotego/jtcores at commit bfced64, as upstream builds it. Clone jtcores at that commit with its submodules, copy `tree/gumbo` to `cores/gumbo` there, then build as upstream: `jtcore gumbo -mister`. See `tree/docs/how_the_cores_are_built.md`. Quartus 17.0.2 was used.
