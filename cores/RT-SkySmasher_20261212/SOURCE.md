# RT-SkySmasher_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-SkySmasher_20261212.rbf`.

- Upstream: https://github.com/rmonic79/Arcade_SkySmasher_MiSTer
- Upstream commit: 30caa1a
- Upstream author: rmonic79
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: board flip made to work, CW text position fixed
- Changed on: 2026-12-12
- `tree/`: upstream commit 30caa1a; skysmasher-boardflip-20261212.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `SkySmasher.sv`
- `rtl/SkySmasher/SkySmasher_main_top.sv`
- `rtl/SkySmasher/SkySmasher_maincpu_map.sv`
- `rtl/SkySmasher/SkySmasher_sprite_renderer.sv`
- `rtl/SkySmasher/SkySmasher_tile_layer.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
