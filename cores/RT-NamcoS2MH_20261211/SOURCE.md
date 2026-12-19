# RT-NamcoS2MH_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-NamcoS2MH_20261211.rbf`.

- Upstream: https://github.com/kuzearcade/Arcade-NamcoSystem2_MiSTer
- Upstream commit: 23e0ae7
- Upstream author: kuzearcade (repo owner)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: OSD flip black screen fixed (flip buffer moved off the DDR ROM-load address); Metal Hawk bitstream (NamcoS2_MH.qsf)
- Changed on: 2026-12-11
- `tree/`: upstream commit 23e0ae7; ns2ccw_flipbuf.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/ns2_flipbuf.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
