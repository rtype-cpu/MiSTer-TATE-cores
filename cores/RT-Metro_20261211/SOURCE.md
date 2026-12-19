# RT-Metro_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-Metro_20261211.rbf`.

- Upstream: https://github.com/decoryah/Arcade-Metro_MiSTer
- Upstream commit: 59bd175
- Upstream author: decoryah (repo owner)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: Varia Metal follows the game's own flip bit (1 line, plus core name)
- Changed on: 2026-12-11
- `tree/`: upstream commit 59bd175; metro_ccwflip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Metro.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
