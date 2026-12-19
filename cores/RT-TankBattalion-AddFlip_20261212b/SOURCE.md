# RT-TankBattalion-AddFlip_20261212b.rbf: source

Complete source of the modified MiSTer core file `RT-TankBattalion-AddFlip_20261212b.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-TankBattalion_MiSTer
- Upstream commit: d176dad
- Upstream author: MiSTerRetroWolf (README.txt)
- Upstream licence, as stated there: none stated for the repository
- Change: added flip: video counters mirrored, no buffer (OSD Flip Screen (added))
- Changed on: 2026-12-12
- `tree/`: the tree the file was built from on the build machine: upstream commit d176dad with tankbatt_cflip.diff applied (TankBattalion.qpf/.qsf are the project files Quartus wrote there)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `Arcade-TankBattalion.sv`
- `rtl/Tankb_fpga.v`

Licence text: none stated upstream.
The upstream author keeps all rights the repository does not grant. This build is offered with credit to the author; the change itself may be used on the same terms as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
