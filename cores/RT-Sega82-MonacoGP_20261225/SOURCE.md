# RT-Sega82-MonacoGP_20261225.rbf: source

Complete source of the modified MiSTer core file `RT-Sega82-MonacoGP_20261225.rbf`.

- Upstream: https://github.com/RodimusFVC/Arcade-Sega82_MiSTer
- Upstream commit: 1a6afc45f131eda50daf47121dee0a5622852232
- Upstream author: Rodimus (RodimusFVC)
- Upstream licence, as stated there: none stated for the repository
- Change: Monaco GP: grey road, green belts, yellow lines, yellow land and the shrub and house strips, after the circuit drawings. Not a flip
- Changed on: 2026-12-25
- `tree/`: upstream commit 1a6afc4 with changes.diff, without the game manuals and pictures of `Useful Information/` and without the upstream core file in `releases/` (none of them is used by the build)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/boards/monacogp/monacogp_board.sv`

Licence text: none stated upstream.
The upstream author keeps all rights the repository does not grant. This build is offered with credit to the author; the change itself may be used on the same terms as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
