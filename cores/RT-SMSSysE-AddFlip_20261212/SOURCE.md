# RT-SMSSysE-AddFlip_20261212.rbf: source

Complete source of the modified MiSTer core file `RT-SMSSysE-AddFlip_20261212.rbf`.

- Upstream: https://github.com/MiSTer-devel/SMS_MiSTer
- Upstream commit: bb77fbd
- Upstream author: MiSTer-devel (GitHub organisation); original core author not verified
- Upstream licence, as stated there: no LICENSE file; the source file headers state GPL version 2 or later
- Change: added flip for System E (lines drawn in reverse order + one-line buffer)
- Changed on: 2026-12-12
- `tree/`: upstream commit bb77fbd; sms_lineflip.diff: git apply -p1
- `changes.diff`: the change against the upstream commit, made from this tree

Changed files, each starting with a dated change line. That comment line was added after the build, so the tree differs from the built source only in those comment lines:

- `SMS.sv`
- `rtl/linerev.sv`
- `rtl/system.vhd`
- `rtl/vdp.vhd`
- `rtl/vdp_main.vhd`

Other changed files (no comment line added):

- `files.qip`

Licence text: `GPL-2.0.txt`, added here because the upstream repository has no licence file.
The change is released under the same licence as the upstream core.

Build: open the Quartus project in `tree/` (.qpf) and compile it for the DE10-Nano, as for the upstream core. Quartus 17.0.2 was used.
