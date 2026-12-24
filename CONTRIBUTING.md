# Contributing

The goal is C/C++ for every function of Crash Nitro Kart (GameCube, USA), and
then a native PS Vita port built from it. You do not need a Vita, and one small
function is a useful contribution.

Two kinds of result are accepted:

- **Matching**: your code compiles to the same bytes as the retail game.
- **Equivalent**: it behaves the same but the bytes differ (register choice,
  instruction order). This is enough for the port, so do not get stuck chasing
  the last few percent.

## Ways to help

| You know | Good place to start |
|---|---|
| Some C, new to decompilation | A pending function under about 200 bytes |
| C++ and PowerPC assembly | Larger pending functions, or turning an `Equivalent` one into a match (`docs/EQUIVALENT.md` says why each one differs) |
| Havok 1.x, qhull or Intrinsic Alchemy | Names, types and structure for that code (`docs/SUBSYSTEMS.md`, `docs/REFERENCES.md`) |
| PS Vita homebrew (vitaGL, VitaSDK) or GameCube GX | The port: `port/README.md` and `PLAN.md` section 5. It is at an early stage and does not boot the game yet |
| No programming | Report wrong names or documentation, and setup steps that failed for you |

## Setup

You need Linux x86-64, `python3` with `venv`, `ninja`, a recent `git` (this
repository uses SHA-256 objects; 2.47 is tested) and **your own dump** of the
USA disc (`GCNE7D`). WSL may work but is untested. On Debian/Ubuntu:

```sh
sudo apt install git python3 python3-venv ninja-build
```

Fork the repository on GitHub, then:

```sh
git clone https://github.com/<you>/crashnk-decomp-gc.git
cd crashnk-decomp-gc
python3 scripts/extract_iso.py "/path/to/your/disc image.iso"
scripts/fetch_tools.sh
python3 configure.py
ninja
```

The image must be an uncompressed ISO (a scrubbed NKit `.iso` works; RVZ, GCZ
and CISO do not). The script checks the SHA-1 of what it extracts. The first
build takes a few minutes and must end with both files `OK`:

```
build/GCNE7D/main.dol: OK
build/GCNE7D/main_rel/main_rel.rel: OK
```

`tools/diffcheck` also needs `qemu-ppc`. `fetch_tools.sh` gets it on
Debian/Ubuntu; elsewhere install QEMU user mode and set `QEMU_PPC` to its path.

If the build changes only blank lines in `config/GCNE7D/splits.txt`, that is
dtk reformatting the file. It is harmless.

## Pick a function and claim it

`tools/factory/fac queue 20` lists ranges of pending code, best first. `hot`
code runs in every frame of a race and helps the port most.

The code is in two modules, with different addresses:

- `dol:` ranges are the addresses that the `fn_80...` names use. Prefer `rel:`
  for now: `dol:` code without a unit cannot be reserved in the queue yet.
- `rel:` ranges are **0xFC higher** than the names and than what `unit.py`
  expects: `rel:7911c` is `fn_1_79020`.

The assembly of pending code is in `build/GCNE7D/asm/` (DOL) and
`build/GCNE7D/main_rel/asm/` (REL). Search there for `.fn <name>`; the next
`.fn` or the `.endfn` line shows where the function ends.

**Open an issue before you start**, with the title `Claim: <function names>`.
An automated pipeline works through the same queue, so without a claim your
function may be finished before you are. Wait for a maintainer to confirm that
the range is reserved. Claim what you can finish in about a week; if you stop,
say so in the issue.

## Decompile it

Example for `fn_1_A9D30`, 68 bytes, from `0xA9D30` up to `0xA9D74`:

```sh
git switch -c fn_1_A9D30

# 1. Create the unit src/rel/rel_a9d30.cpp and register it
python3 tools/factory/unit.py add rel 0xA9D30 0xA9D74

# 2. Get a first draft (a reading aid: it is not code to paste as is)
python3 tools/draft_unit.py rel/rel_a9d30

# 3. Write the C, compile the unit and compare it with retail
ninja build/GCNE7D/src/rel/rel_a9d30.o
python3 tools/ai_instr_align.py rel/rel_a9d30.cpp fn_1_A9D30

# 4. Build, check and commit it
python3 tools/factory/unit.py done rel/rel_a9d30.cpp

# 5. Before the pull request
python3 tools/factory/unit.py check
```

For DOL code, use a folder of `src/` instead of `rel`, for example
`unit.py add ig 0x80012340 0x80012380`.

`done` marks the unit as matching or equivalent, and commits it. For an
equivalent it asks for the reason of each difference
(`--reason 'fn_1_A9D30=register choice only'`) and runs your C against the
retail code on random inputs. A `DIFF` there means the C behaves differently:
fix it.

Use the retail symbol names, inside `extern "C"`. Solved units in the same
folder are the best examples. `docs/MWEPPC_NOTES.md` has notes on the compiler
and `docs/PIPELINE.md` describes the other tools.

## Open a pull request

Push the branch to your fork and open a pull request against `main`. Link the
claim issue and paste the last line of `unit.py check`. Small pull requests
are merged sooner.

CI does not run on pull requests from forks, because it needs the retail files.
A maintainer runs the full check locally before merging.

## Rules

- **Never upload game data**: no ISO, `main.dol`, `main.rel`, assets or raw
  assembly dumps, in commits, issues or pull requests. Do not ask for them or
  link to them. `orig/` and `build/` are ignored by git; keep it that way.
- **No leaked material**: no leaked source code or proprietary SDK files.
- **Do not paste code without a compatible licence.** Some reference projects
  have none (`docs/REFERENCES.md`): you may study their layouts, not copy them.
- **No inline assembly** to force a match.
- **AI tools are allowed.** Much of this project is written with them. You are
  responsible for the result: it has to pass `unit.py check`, and you should be
  able to explain it.
- Do not edit generated files (`build.ninja`, `objdiff.json`, `build/`).

## For maintainers

- Reserve a `rel:` claim by adding its unit to `skip_units` in
  `tools/factory/factory.json`, with the extension (`auto/tu_0a9d30.cpp`), and
  remove it when the work is merged. This holds back the whole unit.
- Fetch the pull request into a local branch
  (`gh pr checkout <number> -b <branch>`), read the diff, then run
  `tools/factory/fac submit <branch>`. Do not use the GitHub merge button: it
  skips the gate.
