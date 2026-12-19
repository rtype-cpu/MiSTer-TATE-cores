# RT-rmGalivan_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-rmGalivan_20261213.rbf`.

- Upstream: https://github.com/rmonic79/rm-Galivan_MiSTer
- Upstream commit: 479ecb9
- Upstream author: rmonic79
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: flipped sprites no longer turned twice (4 lines)
- Changed on: 2026-12-13
- `tree/`: upstream commit 479ecb9; final.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/dangar/dangar_video.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
