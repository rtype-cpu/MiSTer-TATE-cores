# RT-TraverseUSA_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-TraverseUSA_20261213.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-TraverseUSA_MiSTer
- Upstream commit: b119f658d6
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: Dar (darfpga); MiSTer port
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: timing fix: 282 lines at 55.41 Hz instead of 312 at 50.08 Hz (2 lines), not a flip
- Changed on: 2026-12-13
- `tree/`: upstream commit b119f658d6; normalized_0.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/traverse_usa.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
