# RT-jtttnose_20261214.rbf: source

Complete source of the modified MiSTer core file `RT-jtttnose_20261214.rbf`.

- Upstream: https://github.com/jotego/jtcores
- Upstream commit: 9acfbc7d9e
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: asturur (SPDX header); framework by jotego
- Upstream licence, as stated there: branch file header: SPDX GPL-3.0-or-later
- Change: flipped text mirrored around the visible width, 8-line offset negated (3 lines)
- Changed on: 2026-12-14
- Source tree: `jtcores-9acfbc7-source.tar.gz` (the upstream commit with the changes of all the core files built from it)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/ttnose/hdl/jtttnose_obj.v`
- `cores/ttnose/hdl/jtttnose_scr.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: as upstream, `jtcore <core> -mister`.
