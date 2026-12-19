# RT-Suna8bit_20261214.rbf: source

Complete source of the modified MiSTer core file `RT-Suna8bit_20261214.rbf`.

- Upstream: https://github.com/meathax/meatsauce (folder `cores/Suna8bit`)
- Upstream commit: 00383ea
- Upstream author: meathax
- Upstream licence, as stated there: none stated for the repository
- Change: Brick Zone: Flip Screen DIP no longer black, whole picture turned (5 code lines)
- Changed on: 2026-12-14
- `tree/`: upstream commit 00383ea; brickzn_flippos.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/Suna8bit/rtl/suna8_main_memory.sv`
- `cores/Suna8bit/rtl/suna8_sprite_render.sv`

Licence text: none stated upstream.
The upstream author keeps all rights the repository does not grant. This build is offered with credit to the author; the change itself may be used on the same terms as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
