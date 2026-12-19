# RT-mcatadv_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-mcatadv_20261213.rbf`.

- Upstream: https://github.com/decoryah/Arcade-MagicalCatAdventure_Nostradamus_MiSTer
- Upstream commit: 21d1c8b9ba
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: decoryah
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: flipped background scroll fixed (adds the game's constants instead of negating), sprites 2 px
- Changed on: 2026-12-13
- `tree/`: upstream commit 21d1c8b9ba; normalized_0.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/mcatadv_spr.sv`
- `rtl/mcatadv_tmap.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
