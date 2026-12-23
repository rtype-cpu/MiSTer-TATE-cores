# RT-TomSVRYs16-AddFlip_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRYs16-AddFlip_20261210.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6942
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: TomSVR
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip: scroll layers and sprites read mirrored via line buffer, no frame buffer (Paparazzi)
- Changed on: 2026-12-10
- `tree/`: exact built tree (ys16flip_src.tgz)
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `ys16/hdl/jtys16_game.v`
- `ys16/hdl/jtys16_obj.v`
- `ys16/hdl/jtys16_scr.v`
- `ys16/hdl/jtys16_video.v`

Other changed files (no comment line added):

- `ys16/README.md`
- `ys16/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: the core is built inside https://github.com/jotego/jtcores at commit bfced64, in jotego's Docker image `jotego/jtcore20` (Quartus 20.1.1 Lite), as upstream builds it. The exact steps are in `tree/.github/workflows/build.yaml`. In short:

1. Clone jtcores at commit bfced64 and fetch the submodules that the workflow file lists.
2. Copy `tree/ys16` to `cores/ys16` in that clone.
3. Copy `tree/logo/logodata.hex` and `tree/logo/logomap.hex` into `cores/ys16/hdl/`.
4. In the image, run `jtutil seed --max-trials 4 ys16 -mister --nodbg --nolinter`. The core file is written to `release/mister/`.

The build writes its date and time into the core file, so a rebuild differs from the released file in those bytes.
