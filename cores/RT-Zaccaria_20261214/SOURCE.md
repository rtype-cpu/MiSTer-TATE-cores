# RT-Zaccaria_20261214.rbf: source

Complete source of the modified MiSTer core file `RT-Zaccaria_20261214.rbf`.

- Upstream: https://github.com/meathax/meatsauce (folder `cores/mnymny`)
- Upstream commit: 00383ea96e
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: meathax (repo owner); the file headers name asturur
- Upstream licence, as stated there: none stated for the repository; the core's source files carry an SPDX GPL-3.0-or-later header
- Change: flip column fix: per-column scroll and colour read in reverse while the core's flip switch is on (3 lines + 4 wiring)
- Changed on: 2026-12-14
- `tree/`: the snapshot the file was built from on the build machine: meathax/meatsauce cores/mnymny at 00383ea as laid out by upstream's own scripts/prepare_quartus_linux.py (cores, modules, framework, doc and the generated Quartus project in project/), with the change in cores/mnymny/hdl; build_scripts/ holds the scripts used; absolute paths in project/ were rewritten to /build/jackrabt
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `cores/mnymny/hdl/jtmnymny_game.v`
- `cores/mnymny/hdl/jtmnymny_scroll.v`
- `cores/mnymny/hdl/jtmnymny_video.v`

Licence text: `GPL-3.0.txt`, added here because the upstream repository has no licence file (the source file headers name this licence).
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
