# RT-TomSVRSqixMcuFix_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-TomSVRSqixMcuFix_20261213.rbf`.

- Upstream: https://github.com/TomSVR-Mister/TomSVR-Arcade-Cores
- Upstream commit: 1a7b8c6
- Upstream author: TomSVR; MCU module by jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: board flip latch implemented + MCU bit-write fix (6 lines from upstream jtcores)
- Changed on: 2026-12-13
- `tree/`: upstream commit 1a7b8c6 with the board flip change applied
- `changes.diff`: the board flip change against the upstream commit, made from this tree
- The core is built inside https://github.com/jotego/jtcores at commit bfced64, as upstream builds it. One file of jtcores is changed too:
  - `jtcores/modules/jt8051/hdl/jt8051_regs.v`: the changed file (the 8751 MCU's registers)
  - `jtcores-changes.diff`: that change against jtcores commit bfced64 (6 lines changed). It is the same change jotego made upstream in commit 79d481d23.
  - What it does: a bit instruction that writes to PSW, A, B, SP or DPTR stored only the bit value. The MCU could then not select a register bank, and Super Qix gave itself credits with no coin inserted.

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `sqix/hdl/jtsqix_game.v`
- `sqix/hdl/jtsqix_main.v`
- `sqix/hdl/jtsqix_video.v`
- `jtcores/modules/jt8051/hdl/jt8051_regs.v` (in jtcores, not in `tree/`)

Licence text: `tree/LICENSE` (from upstream); for the jtcores file: `jtcores/LICENSE` (GPL-3.0, from jotego/jtcores).
The change is released under the same licence as the upstream core.

Build: the core is built inside https://github.com/jotego/jtcores at commit bfced64, in jotego's Docker image `jotego/jtcore20` (Quartus 20.1.1 Lite), as upstream builds it. The exact steps are in `tree/.github/workflows/build.yaml`. In short:

1. Clone jtcores at commit bfced64 and fetch the submodules that the workflow file lists.
2. Copy `tree/sqix` to `cores/sqix` in that clone.
3. Copy `tree/logo/logodata.hex` and `tree/logo/logomap.hex` into `cores/sqix/hdl/`.
4. Replace `modules/jt8051/hdl/jt8051_regs.v` with the file from `jtcores/` (or apply `jtcores-changes.diff`).
5. In the image, run `jtutil seed --max-trials 4 sqix -mister --nodbg --nolinter`. The core file is written to `release/mister/`.

The build writes its date and time into the core file, so a rebuild differs from the released file in those bytes. Built from this archive with the date and time of the original build put back, the result is identical to the released file.
