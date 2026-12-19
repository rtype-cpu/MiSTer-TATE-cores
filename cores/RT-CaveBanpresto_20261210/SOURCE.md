# RT-CaveBanpresto_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-CaveBanpresto_20261210.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-CaveBanpresto_MiSTer
- Upstream commit: e0a4762
- Upstream author: TheJesusFish (parent repo owner)
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: power-on second CPU reset for the older Air Gallet sets
- Changed on: 2026-12-10
- `tree/`: upstream commit e0a4762; agallet-startup-reset.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/cave/Main.sv`
- `rtl/cave/AirGalletStartupReset.sv`

Other changed files (no comment line added):

- `files.qip`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
