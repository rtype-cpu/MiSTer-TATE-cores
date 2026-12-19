# RT-TaitoF2_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-TaitoF2_20261213.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-TaitoF2_MiSTer
- Upstream commit: 664dbb7
- Upstream author: not verified (not read from the repo)
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: Drift Out (Cameltry conversion): program ROM map 256 KB to 512 KB (1 line), not a flip
- Changed on: 2026-12-13
- `tree/`: upstream commit 664dbb7; driftoutct.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/game_board_config.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
