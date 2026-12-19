# RT-NextSpaceMD-AddFlip_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-NextSpaceMD-AddFlip_20261211.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-NextSpace_MiSTer
- Upstream commit: 70f89d5
- Upstream author: va7deo (parent repo owner)
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: added flip (OSD Flip 180 XOR the core's flip register in the sprite renderer)
- Changed on: 2026-12-11
- `tree/`: upstream commit 70f89d5; NSFlipCCW.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-NextSpaceMD.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
