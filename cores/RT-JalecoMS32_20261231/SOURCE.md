# RT-JalecoMS32_20261231.rbf: source

Complete source of the modified MiSTer core file `RT-JalecoMS32_20261231.rbf`. It takes the place of `RT-JalecoMS32_20261219.rbf`.

- Upstream: https://github.com/ppriest/Arcade-JalecoMS32_MiSTer
- Upstream commit: 0d0613d
- Upstream author: ppriest (repo owner)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Changes of 2026-12-19: V60 ROTC write fix + Flip Screen implemented
- Changes of 2026-12-31: a DDR3 write that has started is always finished before a reset takes effect, and the core starts 1,024 clocks after a restart of the framework. Without them a reset could leave games black until the MiSTer is restarted
- `RT-JalecoMS32_20261231-source.tar.gz`: upstream commit 0d0613d with changes.diff, without the upstream core files in `releases/` and without `scripts/hwlock.py` (none of them is used by the build)
- `changes.diff`: the change against the upstream commit

Changed files, each starting with a dated change line. The lines dated 2026-12-31 were added after the build, so the tree differs from the built source only in those comment lines:

- `MS32.sv`
- `rtl/memory/ms32_ddram_mux.sv`
- `sys/f2sdram_safe_terminator.sv` (the current version of Template_MiSTer)
- `rtl/cpu/v60/s32_v60.sv`
- `rtl/cpu/ms32_cpu_sys.sv`
- `rtl/ms32_core.sv`
- `rtl/video/ms32_sprite_fb.sv`
- `rtl/video/ms32_tilemap.sv`
- `rtl/video/ms32_video.sv`

Other changed files (no comment line added):

- `MS32.qsf`: SEED 2, which meets timing in all four corners
- `releases/Desert War - Wangan Sensou (ver 1.0).mra`
- `releases/The Game Paradise - Master of Shooting! (ver 1.0).mra`

Licence text: `LICENSE` (from upstream). The change is released under the same licence as the upstream core.

Build: open `MS32.qpf` in the source archive and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used. It needs about 9 GB of memory.
