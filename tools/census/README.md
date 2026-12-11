# tools/census - execution census for Crash Nitro Kart (GCNE7D)

Which functions actually run in Dolphin, how often, and how many bytes per
subsystem / decomp state that represents.  PLAN.md plan v3 item 1; the
committed summary is `docs/CENSUS.md`.

The census drives Dolphin's PowerPC GDB stub (`Dolphin.General.GDBSocket`,
a Unix socket: TCP stalls ~90 ms per reply):

- **entry coverage**: a one-shot execute breakpoint on every function entry
  of `main.dol` from the first instruction.  `OSLink` is one of them: its
  `r3` is the address `main.rel` was linked at, so every REL entry is armed
  at that point too.  A hit removes its breakpoint and records the function.
- **PC sampling**: between stops the CPU is interrupted and the PC read,
  which weights functions by CPU time.
- **frame windows**: every `--round-every` seconds the functions entered so
  far are armed again for one whole game frame, delimited on
  `VISetNextFrameBuffer`; entered in >= 90 % of the windows = hot.
- Breakpoints need `Dolphin.Interface.DebugModeEnabled` (the JIT compiles no
  breakpoint check without it); the tool enables it and hides the debugger
  widgets in its own user directory.

## Requirements

- A GameCube image of GCNE7D (ISO; the NKit ISO works with
  `Dolphin.Interface.SkipNKitWarning`).
- Dolphin with GDB stub support (flatpak `org.DolphinEmu.dolphin-emu`).
- For `--auto`: `Xvfb` and `xdotool` (a private display is started when
  `--display` is not given).

## One command while you play

```sh
tools/census/census.py --play --image "/path/to/Crash Nitro Kart (USA).iso"
```

Boot, play a menu or two, one full race, the results screen, then close
Dolphin.  The report is written when Dolphin exits.  Your Dolphin settings,
controllers, memory cards and save states are not touched (own `-u` dir).
Every newly entered function is logged live, so the terminal shows progress.

## Automated run

```sh
tools/census/census.py --auto --image /path/to/game.iso --out /var/tmp/census
```

`--auto` starts a private Xvfb, scripts the boot -> menus -> race input
(xdotool, keys are pressed once the game stopped entering new functions) and
holds the accelerator afterwards.  Useful options:

| option | meaning |
|---|---|
| `--duration S` | seconds to run (default 300 for `--auto`, until exit for `--play`) |
| `--no-breakpoints` | PC sampling only: no entry coverage, no frame windows |
| `--round-every S` | seconds between frame windows (default 20, 0 = none) |
| `--keys "..."` | xdotool key sequence (default `Return x Return x Return z ...`) |
| `--hold KEY` | key held after the sequence (default `x`, the accelerator) |
| `--backend NAME` | video backend (default `Null` for `--auto`, `OGL` for `--play`) |

## Output

`<out>/samples.jsonl` - one record per sample, coverage hit, frame window,
key press and REL load address.  `<out>/report.md` and `<out>/functions.tsv` -
totals, bytes per module / subsystem / decomp state, hot functions not yet
decompiled (largest first), top functions by CPU, and the frame windows.
Rebuild the report from the raw records with:

```sh
python3 tools/census/report.py <out> [--hot-from S] [--hot-to S]
```

## Caveats

- "Never" is a statement about the scenario that was played, not about dead
  code: one race does not exercise other modes, tracks, characters, items or
  error paths.
- Sampling weights by CPU time; a function that runs often but briefly can
  rank below a long-running idle loop.  Entry coverage is exact, frequency
  is sampled.
- Debug mode (needed for breakpoints) runs the game slower than normal
  Dolphin, so a scripted run takes longer than the same play on a desktop.
- The scripted sequence reaches a race; the results screen is only covered
  when a human plays (`--play`).
