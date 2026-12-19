# RT-SuperBreakout-AddFlip_20261212b.rbf: source

Complete source of the modified MiSTer core file `RT-SuperBreakout-AddFlip_20261212b.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-SuperBreakout_MiSTer
- Upstream commit: ec08090
- Upstream author: not verified (not read from the repo)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip: video counters mirrored, no buffer (OSD Flip 180 (added))
- Changed on: 2026-12-12
- `tree/`: upstream commit ec08090; superbreakout_ctrflip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-SuperBreakout.sv`
- `rtl/cpu_mem.vhd`
- `rtl/motion.vhd`
- `rtl/playfield.vhd`
- `rtl/super_breakout.vhd`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
