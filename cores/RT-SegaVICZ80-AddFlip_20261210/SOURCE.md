# RT-SegaVICZ80-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-SegaVICZ80-AddFlip_20261210.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-SegaVICZ80_MiSTer
- Upstream commit: 16386ffec0
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: JimmyStones (README credits)
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 3 or later
- Change: added flip: video RAM read mirrored, no buffer (Pulsar), OSD Flip 180 (added)
- Changed on: 2026-12-10
- `tree/`: exact built tree (vicflip_src.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `src/Arcade-SegaVICZ80.sv`
- `src/rtl/system.v`

Other changed files (no comment line added):

- `src/README.MD`

Licence text: `GPL-3.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
