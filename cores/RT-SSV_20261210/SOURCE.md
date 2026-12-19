# RT-SSV_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-SSV_20261210.rbf`.

- Upstream: https://github.com/zakk4223/SVV
- Upstream commit: 6e83ce5
- Upstream author: zakk4223 (repo owner); records say all commits are by meathax
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: Flip Screen DIP turns the whole picture (tilemaps mirrored, sprites repositioned)
- Changed on: 2026-12-10
- `tree/`: upstream commit 6e83ce5; ssv-screen-flip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/video/ssv_bg_renderer.sv`
- `rtl/video/ssv_cached_sprite_renderer.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
