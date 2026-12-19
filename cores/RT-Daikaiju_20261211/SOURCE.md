# RT-Daikaiju_20261211.rbf: source

Complete source of the modified MiSTer core file `RT-Daikaiju_20261211.rbf`.

- Upstream: https://github.com/meathax/meatsauce (folder `cores/Daikaiju`)
- Upstream commit: 00383ea
- Upstream author: meathax (repo owner)
- Upstream licence, as stated there: none stated for the repository
- Change: retime to 15.625 kHz + fix of the board-flip background row order
- Changed on: 2026-12-11
- `tree/`: upstream commit 00383ea; daifliprt_full.diff: git apply -p1 in cores\Daikaiju
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/Daikaiju/Daikaiju.sv`
- `cores/Daikaiju/rtl/video_geometry.sv`
- `cores/Daikaiju/rtl/video_renderer.sv`
- `cores/Daikaiju/rtl/video_timing.sv`

Licence text: none stated upstream.
The upstream author keeps all rights the repository does not grant. This build is offered with credit to the author; the change itself may be used on the same terms as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
