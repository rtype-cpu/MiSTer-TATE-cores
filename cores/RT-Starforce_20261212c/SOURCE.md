# RT-Starforce_20261212c.rbf: source

Complete source of the modified MiSTer core file `RT-Starforce_20261212c.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-StarForce_MiSTer
- Upstream commit: 0075f46
- Upstream author: madoov (parent repo owner); author inside files not checked
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: stock OSD Flip Screen wired to the board flip line, scroll and sprite offsets adjusted (29 added, 6 removed)
- Changed on: 2026-12-12
- `tree/`: upstream commit 0075f46; rt-starforce-scrollfix-c.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-Starforce.sv`
- `rtl/NANO_STARFORC.v`
- `rtl/STARFORC_board2.v`
- `rtl/STARFORC_board3.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
