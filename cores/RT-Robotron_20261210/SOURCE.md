# RT-Robotron_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-Robotron_20261210.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Robotron_MiSTer
- Upstream commit: a83916f9c0
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: board screen-flip line driven from the OSD, pixel pair swapped while flipped
- Changed on: 2026-12-10
- `tree/`: exact built tree (src_robB.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `robB/Arcade-Robotron.sv`
- `robB/rtl/williams_cpu.vhd`
- `robB/rtl/williams_soc.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
