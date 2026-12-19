# RT-AtomiswaveDV1-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-AtomiswaveDV1-AddFlip_20261210.rbf`.

- Upstream: https://github.com/decoryah/Arcade-Atomiswave_MiSTer
- Upstream commit: 94df16f
- Upstream author: decoryah (repo owner)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip (OSD Flip 180, reads the core's own scan-out frame buffer in reverse)
- Changed on: 2026-12-10
- `tree/`: upstream commit 94df16f; awflip-flip180.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Atomiswave.sv`
- `rtl/aw2d_scanout.sv`
- `rtl/aw2d_sys.sv`
- `rtl/aw_sys.sv`
- `rtl/holly_pvr.sv`
- `sim/sys/tb_aw_top.sv`
- `sim/sys/tb_pvr_top.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
