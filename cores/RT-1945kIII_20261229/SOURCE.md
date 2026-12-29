# RT-1945kIII_20261229.rbf: source

Complete source of the modified MiSTer core file `RT-1945kIII_20261229.rbf`.

- Upstream: https://github.com/shmupfan/Arcade-1945kIII_MiSTer
- Upstream commit: aec2ab8
- Upstream author: shmupfan
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: memory timing only. The SDRAM clock runs 1.3 ns earlier (-3968 ps instead of -2646 ps), and each data pin has its own output enable register
- Changed on: 2026-12-29
- `tree/`: upstream commit aec2ab8 with `changes.diff` applied
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `pll/pll_0002.v`
- `rtl/k3_sdram.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
