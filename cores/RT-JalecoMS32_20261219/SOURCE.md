# RT-JalecoMS32_20261219.rbf: source

Complete source of the modified MiSTer core file `RT-JalecoMS32_20261219.rbf`.

- Upstream: https://github.com/ppriest/Arcade-JalecoMS32_MiSTer
- Upstream commit: 0d0613d
- Upstream author: ppriest (repo owner)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: V60 ROTC write fix + Flip Screen implemented
- Changed on: 2026-12-19
- `tree/`: upstream commit 0d0613d; pr1-rotc-fix.diff and pr2-flip-screen.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/cpu/v60/s32_v60.sv`
- `rtl/cpu/ms32_cpu_sys.sv`
- `rtl/ms32_core.sv`
- `rtl/video/ms32_sprite_fb.sv`
- `rtl/video/ms32_tilemap.sv`
- `rtl/video/ms32_video.sv`

Other changed files (no comment line added):

- `releases/Desert War - Wangan Sensou (ver 1.0).mra`
- `releases/The Game Paradise - Master of Shooting! (ver 1.0).mra`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
