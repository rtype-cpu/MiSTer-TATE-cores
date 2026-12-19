# RT-Pacman-JrFlip_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-Pacman-JrFlip_20261213.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-Pacman_MiSTer
- Upstream commit: 6b5ccb0
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: Flip Screen turns the Jr. Pac-Man background layout and scroll too
- Changed on: 2026-12-13
- `tree/`: upstream commit 6b5ccb0; final.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/pacman.vhd`
- `rtl/pacman_video.vhd`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
