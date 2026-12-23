# RT-TomSVRGalpin-AddFlip_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRGalpin-AddFlip_20261212.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6
- Upstream author: TomSVR
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: added flip: bitmap, tilemap and sprites read mirrored, no buffer (22 added, 5 removed)
- Changed on: 2026-12-12
- `tree/`: upstream commit 1a7b8c6; tomsvr_galpin_addflip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `galpin/hdl/jtgalpin_fg.v`
- `galpin/hdl/jtgalpin_game.v`
- `galpin/hdl/jtgalpin_video.v`

Other changed files (no comment line added):

- `galpin/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: the core is built inside https://github.com/jotego/jtcores at commit bfced64, in jotego's Docker image `jotego/jtcore20` (Quartus 20.1.1 Lite), as upstream builds it. The exact steps are in `tree/.github/workflows/build.yaml`. In short:

1. Clone jtcores at commit bfced64 and fetch the submodules that the workflow file lists.
2. Copy `tree/galpin` to `cores/galpin` in that clone.
3. Copy `tree/logo/logodata.hex` and `tree/logo/logomap.hex` into `cores/galpin/hdl/`.
4. In the image, run `jtutil seed --max-trials 4 galpin -mister --nodbg --nolinter`. The core file is written to `release/mister/`.

The build writes its date and time into the core file, so a rebuild differs from the released file in those bytes.
