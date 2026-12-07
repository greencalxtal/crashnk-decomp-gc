# Crash Nitro Kart (GameCube) — matching decompilation

Work-in-progress matching decompilation of **Crash Nitro Kart (USA, `GCNE7D`)**
for the Nintendo GameCube, following the same dtk-based method used by
[`crashwoc-decomp-gc`](https://github.com/greencalxtal/crashwoc-decomp-gc)
(`vita-port` branch).

Targets:

- `sys/main.dol` — Metrowerks CodeWarrior runtime + Velocity engine.
- `sys/main.rel` — REL v3 game module.

This repository contains **no game assets and no game code from the disc**.
You must provide your own legally obtained copy of the game; the extraction
script reads it locally and everything derived from it stays in `orig/`
(gitignored).

The living plan, current state and task order are in [`PLAN.md`](PLAN.md).

## Quick start

```sh
python3 scripts/extract_iso.py "/path/to/Crash Nitro Kart (USA).nkit.iso"
python3 configure.py
ninja
ninja progress
```

Toolchain (`dtk`, `mwcc`/CodeWarrior, binutils, wibo, objdiff-cli) is installed
under `build/tools/` and `build/compilers/` (gitignored) by
`tools/download_tool.py`.
