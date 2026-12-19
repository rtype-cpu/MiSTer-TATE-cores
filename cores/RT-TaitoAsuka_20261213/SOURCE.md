# RT-TaitoAsuka_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-TaitoAsuka_20261213.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-TaitoAsuka_MiSTer
- Upstream commit: 747a777b41
- The upstream commit was not recorded at build time. It was identified afterwards: the change applies exactly to the files of this commit.
- Upstream author: rmonic79 (parent repo owner; AUTHORS.md not read)
- Upstream licence, as stated there: GPL-2.0 (LICENSE file)
- Change: flipped text layer 7 px offset fixed (2 lines)
- Changed on: 2026-12-13
- `tree/`: upstream commit 747a777b41; normalized_0.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/asuka/tc_mame/tc0100scn_cadash.sv`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
