# RT-SMSSysE-GameFlip_20261213b.rbf: source

Complete source of the modified MiSTer core file `RT-SMSSysE-GameFlip_20261213b.rbf`.

- Upstream: https://github.com/MiSTer-devel/SMS_MiSTer
- Upstream commit: bb77fbd
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: OSD Game Flip: the game's own cocktail flip enabled by substituting 40 program bytes on ROM reads, plus 8 pixel sync move
- Changed on: 2026-12-13
- `tree/`: upstream commit bb77fbd; gameflip-smssyse_b.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `SMS.sv`
- `rtl/system.vhd`
- `rtl/video.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
