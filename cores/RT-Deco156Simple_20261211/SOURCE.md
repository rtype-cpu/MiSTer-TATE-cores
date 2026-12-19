# RT-Deco156Simple_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-Deco156Simple_20261211.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Deco156Simple_Mister
- Upstream commit: 2a5bdc7
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: the game's own test-menu flip bit honoured (tile counters and sprites reversed)
- Changed on: 2026-12-11
- `tree/`: upstream commit 2a5bdc7; Deco156GFlipF.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/cninja/jtcninja_deco16.v`
- `rtl/cninja/jtcninja_decospr.v`
- `rtl/osman/jtosman_video.v`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
