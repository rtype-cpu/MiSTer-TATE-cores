# Replaced by the author's own core: jtbubl

This core stops Tokio from freezing in its demo. jotego's own jtbubl core has the same fix in the version of 2026-12-27 and later.
It was tested with Tokio on a real CRT on 2026-12-30, in both directions: 10 minutes of demo each way without a freeze.
**Use the author's core. The modified core in this folder is no longer needed.**

- The author's core: [jotego/jtcores](https://github.com/jotego/jtcores), installed by update_all as `jtbubl.rbf`
- Games: Tokio - Scramble Formation (3 versions)

## With MiSTer-TATE

1. Run update_all. This installs the author's core.
2. Open [MiSTer-TATE](https://github.com/rtype-cpu/MiSTer-TATE) and press *Install*. From version 1.9.3 on, Tokio then uses the author's core.

Version 1.9.2 and older keep using the modified core, which runs Tokio just as well. Newer versions use it only until the author's
fixed core is on the MiSTer. That is why the file is still here.

What the modified core changed is in [SOURCE.md](SOURCE.md) and [changes.diff](changes.diff).
