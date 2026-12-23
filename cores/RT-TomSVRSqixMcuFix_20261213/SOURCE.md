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

Build: clone jotego/jtcores at commit bfced64 with its submodules, copy `tree/sqix` to `cores/sqix` there, replace `modules/jt8051/hdl/jt8051_regs.v` with the file from `jtcores/` (or apply `jtcores-changes.diff`), then build as upstream: `jtcore sqix -mister`. See `tree/docs/how_the_cores_are_built.md`. Quartus 17.0.2 was used.
