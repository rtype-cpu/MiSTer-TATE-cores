# RT-Joust2-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-Joust2-AddFlip_20261210.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Joust2_MiSTer
- Upstream commit: dd09dfa
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: new OSD Flip Screen XOR the board flip latch (scanner reads backwards)
- Changed on: 2026-12-10
- `tree/`: upstream commit dd09dfa; j2fliptest-joust2.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-Joust2.sv`
- `rtl/williams2.vhd`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
