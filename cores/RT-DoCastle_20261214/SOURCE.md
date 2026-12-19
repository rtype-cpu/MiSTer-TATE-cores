# RT-DoCastle_20261214.rbf: source

Complete source of the modified MiSTer core file `RT-DoCastle_20261214.rbf`.

- Upstream: https://github.com/meathax/meatsauce (folder `cores/mrdo`)
- Upstream commit: 00383ea96e
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: meathax (repo owner)
- Upstream licence, as stated there: none stated for the repository
- Change: OSD Flip Screen (board) toggles the board flip latch + sprite line-buffer fix
- Changed on: 2026-12-14
- `tree/`: upstream commit 00383ea96e; normalized_0.diff: git apply -p1 in cores\mrdo; normalized_sprflip.diff: git apply -p1 in cores\mrdo
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/mrdo/Universal_DoCastle.sv`
- `cores/mrdo/rtl/docastle_core.sv`
- `cores/mrdo/rtl/docastle_video.sv`

Licence text: none stated upstream.
The upstream author keeps all rights the repository does not grant. This build is offered with credit to the author; the change itself may be used on the same terms as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
