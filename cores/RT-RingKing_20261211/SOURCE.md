# RT-RingKing_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-RingKing_20261211.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-RingKing_MiSTer
- Upstream commit: cbd3223
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: board flip latch (D800 bit 7) wired, XOR new OSD flip; mirrored render coordinates
- Changed on: 2026-12-11
- `tree/`: upstream commit cbd3223; RKFlipCCW.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-RingKing.sv`
- `rtl/core.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
