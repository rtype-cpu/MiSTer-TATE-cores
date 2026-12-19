# RT-jtkchamp-NmiFix_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-jtkchamp-NmiFix_20261212.rbf`.

- Upstream: https://github.com/jotego/jtcores
- Upstream commit: e379464c
- Upstream author: jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: load fix: NMI enable cleared at reset (1 line)
- Changed on: 2026-12-12
- Source tree: `jtcores-e379464-source.tar.gz` (the upstream commit with the changes of all the core files built from it)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/kchamp/hdl/jtkchamp_main.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: as upstream, `jtcore <core> -mister`.
