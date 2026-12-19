# RT-jts18_20261212b.rbf: source

Complete source of the modified MiSTer core file `RT-jts18_20261212b.rbf`.

- Upstream: https://github.com/jotego/jtcores
- Upstream commit: 3cd25f8
- Upstream author: jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: board flip wired to OSD + added flip of the Mega Drive VDP layer (reversed line order, 1-line buffer)
- Changed on: 2026-12-12
- `tree/`: upstream commit 3cd25f8; s18-full_20261212b.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/harier/hdl/jtharier_video.v`
- `cores/outrun/hdl/jtoutrun_video.v`
- `cores/s16/hdl/jts16_char.v`
- `cores/s16/hdl/jts16_game.v`
- `cores/s16/hdl/jts16_mmr.v`
- `cores/s16/hdl/jts16_obj.v`
- `cores/s16/hdl/jts16_obj_scan.v`
- `cores/s16/hdl/jts16_scr.v`
- `cores/s16/hdl/jts16_tilemap.v`
- `cores/s16/hdl/jts16_video.v`
- `cores/s18/hdl/jts18_game.v`
- `cores/s18/hdl/jts18_vdp.v`
- `cores/s18/hdl/jts18_video.v`
- `cores/s18/hdl/jts18_video16.v`
- `cores/s18/hdl/ym7101.v`

Other changed files (no comment line added):

- `cores/s16/cfg/macros.def`
- `cores/s18/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: as upstream, `jtcore <core> -mister`.
