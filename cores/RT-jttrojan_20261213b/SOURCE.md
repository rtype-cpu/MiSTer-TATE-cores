# RT-jttrojan_20261213b.rbf: source

Complete source of the modified MiSTer core file `RT-jttrojan_20261213b.rbf`.

- Upstream: https://github.com/jotego/jtcores
- Upstream commit: 3cd25f8bc4
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: Avengers logo layer offsets follow the Flip Screen DIP (2 lines)
- Changed on: 2026-12-13
- Source tree: `jtcores-3cd25f8-source.tar.gz` (the upstream commit with the changes of all the core files built from it)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/trojan/hdl/jttrojan_video.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: as upstream, `jtcore <core> -mister`.
