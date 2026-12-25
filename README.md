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

The living plan, current state and task order are in [`PLAN.md`](PLAN.md);
the wiki/SDK transfer sources analysed are in
[`docs/REFERENCES.md`](docs/REFERENCES.md).

Want to help? Start with [`CONTRIBUTING.md`](CONTRIBUTING.md).

## Progress

Current status of the byte-exact matching (both `main.dol` and `main.rel`
match their retail SHA-1s):

| metric | value |
|---|---|
| Code decompiled | **29.82 %** (1,512,056 / 5,070,228 bytes) |
| Functions matched | 14,195 / 22,050 |
| Matched or equivalent (`docs/EQUIVALENT.md`) | 93.16 % (21,287 functions) |
| Source units complete | 8,700 / 13,063 |

After any build, `python3 tools/update_readme.py` rewrites this table from
`build/GCNE7D/report.json` (objdiff format); `--check` fails when it drifts.

The project is **not yet listed** on [decomp.fun](https://decomp.fun)
(the successor of decomp.dev, which is no longer accepting new projects).
To list it: upload the objdiff report as a GitHub Actions artifact from the
default branch, then paste the repository URL at
[decomp.fun/submit](https://decomp.fun/submit/) (requires signing in with
GitHub). Note the build needs a legally obtained copy of the ISO, so the CI
workflow must provide it through a secret.

## Quick start

```sh
python3 scripts/extract_iso.py "/path/to/Crash Nitro Kart (USA).nkit.iso"
python3 configure.py
ninja
ninja progress
```

Toolchain (`dtk`, `mwcc`/CodeWarrior, binutils, wibo, objdiff-cli) is installed
under `build/tools/` and `build/compilers/` (gitignored) by
`scripts/fetch_tools.sh`, together with `m2c` and `decomp-permuter`.
