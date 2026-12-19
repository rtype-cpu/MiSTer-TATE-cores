# RT-jtslap_20261213.rbf: source

Complete source of the modified MiSTer core file `RT-jtslap_20261213.rbf`.

- Upstream: https://github.com/jotego/jtcores
- Upstream commit: bfced64dad
- The upstream commit was not recorded at build time. It was identified afterwards from the build records.
- Upstream author: jotego
- Upstream licence, as stated there: GPL-3.0 (LICENSE file)
- Change: no functional change: JTFRAME_SKIP line removed so the core builds for MiSTer, plus the generated jtslap_header.v
- Changed on: 2026-12-13
- Source tree: `jtcores-bfced64-source.tar.gz` (the upstream commit with the changes of all the core files built from it)
- `changes.diff`: the change against the upstream commit, made from this tree

Other changed files (no comment line added):

- `cores/slap/cfg/macros.def`

Licence text: `tree/LICENSE` (from upstream).
The change is released under the same licence as the upstream core.

Build: as upstream, `jtcore <core> -mister`.
