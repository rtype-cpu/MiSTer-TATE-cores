# RT-jtsbaskt_20261212b.rbf: source

Complete source of the modified MiSTer core file `RT-jtsbaskt_20261212b.rbf`.

- Upstream: https://github.com/jotego/jtcores
- Upstream commit: e379464c
- Upstream author: jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: board flip wired to OSD with the sprites turned too (13 added, 6 changed)
- Changed on: 2026-12-12
- Source tree: `jtcores-e379464-source.tar.gz` (the upstream commit with the changes of all the core files built from it)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/sbaskt/hdl/jtsbaskt_game.v`
- `cores/sbaskt/hdl/jtsbaskt_obj.v`

Other changed files (no comment line added):

- `cores/sbaskt/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: as upstream, `jtcore <core> -mister`.
