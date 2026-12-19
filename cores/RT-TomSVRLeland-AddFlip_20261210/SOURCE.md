# RT-TomSVRLeland-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRLeland-AddFlip_20261210.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6
- Upstream author: TomSVR; Leland core by shimian5 (TomSVR README credits)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file at repo root and leland/LICENSE in our tarball)
- Change: added flip: reads the core's own retimer frame store in reverse, no extra buffer
- Changed on: 2026-12-10
- `tree/`: exact built tree (leland_flip_src.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `leland/Leland.sv`
- `leland/rtl/video/leland_retimer.sv`

Licence text: `GPL-3.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
