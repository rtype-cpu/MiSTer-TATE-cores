# RT-FireTrap_20270101.rbf: source

Complete source of the MiSTer core file `RT-FireTrap_20270101.rbf`.

- Upstream: https://github.com/Usquebagh/Arcade-FireTrap_MiSTer
- Upstream commit: 029dd2c67585107527fcc9700e83052599b6e69a
- Upstream author: Usquebagh (repo owner)
- Upstream licence, as stated there: GPL-3.0
- Change: none in the source: a build of the author's newest source, which has the author's own repair of lost sound commands. The author's last released file is one day older and can start without sound
- `RT-FireTrap_20270101-source.tar.gz`: the source as it was built

`mra/` has the author's files with only the core's name changed. ROMs are not included.

Licence text: `LICENSE` (from upstream).

Build: open the Quartus project in the source archive (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used. Timing is met in all four corners.
