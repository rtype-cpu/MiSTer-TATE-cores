# RT-Defender_20261209.rbf: source

Complete source of the modified MiSTer core file `RT-Defender_20261209.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Defender_MiSTer
- Upstream commit: 041e62c
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: Colony 7 gets the board flip; Flip Screen shown in the OSD
- Changed on: 2026-12-09
- `tree/`: upstream commit 041e62c; colony7-flip.patch: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-Defender.sv`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
