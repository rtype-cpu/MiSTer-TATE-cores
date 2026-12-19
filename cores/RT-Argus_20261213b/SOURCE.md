# RT-Argus_20261213b.rbf: source

Complete source of the modified MiSTer core file `RT-Argus_20261213b.rbf`.

- Upstream: https://github.com/meathax/meatsauce (folder `cores/argus`)
- Upstream commit: 00383ea
- Upstream author: meathax (repo owner)
- Upstream licence, as stated there: none stated for the repository
- Change: 15.23 kHz retime, terrain right while flipped, added 30 pixel sync adjust
- Changed on: 2026-12-13
- `tree/`: upstream commit 00383ea; rt-argus-full.diff: git apply -p1 in cores\argus
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/argus/Argus.sv`
- `cores/argus/rtl/argus_machine.sv`
- `cores/argus/rtl/argus_raster.sv`
- `cores/argus/rtl/pll/pll_0002.v`
- `cores/argus/rtl/video/argus_video.sv`
- `cores/argus/rtl/video/argus_video_rom_cache.sv`
- `cores/argus/rtl/video/valtric/argus_video_valtric.sv`

Other changed files (no comment line added):

- `cores/argus/Argus.qsf`
- `cores/argus/rtl/framework/argus_external_io.sdc`

Licence text: none stated upstream.
The upstream author keeps all rights the repository does not grant. This build is offered with credit to the author; the change itself may be used on the same terms as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
