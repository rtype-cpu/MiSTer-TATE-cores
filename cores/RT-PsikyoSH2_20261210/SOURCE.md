# RT-PsikyoSH2_20261210.rbf: source

Complete source of the modified MiSTer core file `RT-PsikyoSH2_20261210.rbf`.

- Upstream: https://github.com/MiSTer-devel/Arcade-PsikyoSH2_MiSTer
- Upstream commit: c0d6144
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: game's test-menu Screen = Reverse honoured (register 0x0C flip bits)
- Changed on: 2026-12-10
- `tree/`: upstream commit c0d6144; psh2-screen-flip.diff: git apply -p0 in rtl
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `rtl/PSH2/PS6406B.sv`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
