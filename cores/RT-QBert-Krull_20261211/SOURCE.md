# RT-QBert-Krull_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-QBert-Krull_20261211.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-QBert_MiSTer
- Upstream commit: 1003036160
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: Krull made to run on the Q*bert core (tile RAM writes, inputs, ROM offsets, sound ROM); no flip change
- Changed on: 2026-12-11
- `tree/`: upstream commit 1003036160; normalized_0.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-QBert.sv`
- `rtl/ma216_board.v`
- `rtl/mylstar_board.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
