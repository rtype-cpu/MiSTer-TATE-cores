# RT-MCR3Scroll-AddFlip_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-MCR3Scroll-AddFlip_20261211.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-MCR3Scroll_MiSTer
- Upstream commit: 7256848
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: added flip (OSD Flip 180, whole picture turned in the core)
- Changed on: 2026-12-11
- `tree/`: upstream commit 7256848; SHFlipCCW.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-MCR3Scroll.sv`
- `rtl/mcr3scroll.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
