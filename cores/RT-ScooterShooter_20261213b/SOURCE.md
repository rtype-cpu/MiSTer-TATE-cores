# RT-ScooterShooter_20261213b.rbf: source

Complete source of the modified MiSTer core file `RT-ScooterShooter_20261213b.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-ScooterShooter_MiSTer
- Upstream commit: 8f8b9a9994
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: sprites mirrored by the 005849 when its flip bit is set; picture blanked outside the window
- Changed on: 2026-12-13
- `tree/`: upstream commit 8f8b9a9994; normalized_0.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-ScooterShooter.sv`
- `rtl/custom/k005849.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
