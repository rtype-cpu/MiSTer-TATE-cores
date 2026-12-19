# RT-MCR1_20261213b.rbf: source

Complete source of the modified MiSTer core file `RT-MCR1_20261213b.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-MCR1_MiSTer
- Upstream commit: 1621677
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: flipped sprites aligned, Kick (cocktail) unmirrored, added 17 pixel sync move while flipped
- Changed on: 2026-12-13
- `tree/`: upstream commit 1621677; rt-mcr1d.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-MCR1.sv`
- `rtl/mcr1.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
