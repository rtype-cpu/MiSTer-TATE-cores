# RT-PWB351024A_20261214.rbf: source

Complete source of the modified MiSTer core file `RT-PWB351024A_20261214.rbf`.

- Upstream: https://github.com/meathax/meatsauce (folder `cores/KonamiPWB351024A`)
- Upstream commit: 00383ea96e
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: meathax (repo owner)
- Upstream licence, as stated there: none stated for the repository; the core's source files carry an SPDX GPL-3.0-or-later header
- Change: 16 pixel offset for tiles and sprites with the Flip Screen DIP on (Devastators)
- Changed on: 2026-12-14
- `tree/`: upstream commit 00383ea96e; normalized_0.diff: git apply -p1 in cores\KonamiPWB351024A
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/KonamiPWB351024A/rtl/video/pwb_sprite_obj.sv`
- `cores/KonamiPWB351024A/rtl/video/pwb_tilemap.sv`
- `cores/KonamiPWB351024A/rtl/video/pwb_video.sv`

Licence text: `GPL-3.0.txt`, added here because the upstream repository has no licence file (the source file headers name this licence).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
