# tools/census - execution census for Crash Nitro Kart (GCNE7D)

Which functions actually run in Dolphin, how often, and how many bytes per
subsystem / decomp state that represents.  PLAN.md plan v3 item 1; the
committed summary is `docs/CENSUS.md`.

The census drives Dolphin's PowerPC GDB stub (`Dolphin.General.GDBSocket`,
a Unix socket: TCP stalls ~90 ms per reply):

- **entry coverage**: a one-shot execute breakpoint on every function entry
  of `main.dol` from the first instruction.  `Link` (called by `OSLink`) is
  one of them: its `r3` is the module header, i.e. the address `main.rel`
  was loaded at, so every REL entry is armed at that point too.  A hit
  removes its breakpoint and records the function.
- **PC sampling**: between stops the CPU is interrupted and the PC read,
  which weights functions by CPU time.
- **frame windows**: every `--round-every` seconds the functions entered so
  far are armed again for one whole game frame, delimited on
  `VISetNextFrameBuffer`; a function entered in >= 90 % of the windows used
  is hot.  In `--auto` the windows are taken during the race only.
- **speed**: the VI retrace counter (`retraceCount`, r13 - 0x7BDC) is read
  every second; the status line shows emulation speed from it.

Dolphin settings the tool sets on the command line, in its own user
directory only:

| setting | why |
|---|---|
| `Interface.DebugModeEnabled` | the JIT compiles no breakpoint check without it; the debugger widgets are hidden in `Config/Qt.ini`, otherwise the code view refreshes on every pause and Dolphin deadlocks |
| `Interface.SkipNKitWarning` | the NKit image runs as is; no copy is made |
| `Analytics.PermissionAsked`, `Interface.ConfirmStop=False` | no dialogs |
| `Input.BackgroundInput` (`--auto`) | the pipe pad is read without window focus |

## Requirements

- A GameCube image of GCNE7D (ISO or NKit ISO), read only.
- Dolphin with GDB stub support and the Pipe input device (Linux/macOS
  builds; tested with flatpak `org.DolphinEmu.dolphin-emu` 2609).
- For `--auto`: `Xvfb` (a private display is started unless `--display` is
  given).  No window manager, xdotool or focus is needed.

## One command while you play

```sh
tools/census/census.py --play --image "/path/to/Crash Nitro Kart (USA).nkit.iso" --out /var/tmp/cnk-census/play
```

Play the menus, one full race and the results screen, then close Dolphin;
the report is written when Dolphin exits.  Your pad mapping is copied (read
only) from your Dolphin config, `--keyboard` keeps Dolphin's keyboard
defaults instead.  Your Dolphin settings, memory cards and save states are
not touched: the run has its own `-u` directory under `--out`.  Every newly
entered function is logged live.  `--play` takes no frame windows by
default (each one stalls the game for seconds): it adds coverage, and the
merged report (below) takes hot from the `--auto` race.  Breakpoints make the first seconds of
every new screen slow (the JIT re-checks ~20,000 breakpoints per compiled
instruction); once a scene's code is compiled the game runs at full speed.

## Automated run

```sh
tools/census/census.py --auto --image /path/to/game.nkit.iso --out /var/tmp/cnk-census/auto --duration 900
```

`--auto` starts a private Xvfb and the Null video backend, and drives pad 1
through Dolphin's Pipe input device (a FIFO, `<user>/Pipes/census`, mapped in
the run's own `GCPadNew.ini`).  How many presses the logos, title, intro and
"save options" screen need depends on timing, so the default script,
`UNTIL:rel:1C7A6C D_DOWN A A A A A`, first presses A until a function of the
main menu runs (`fn_1_1C7A6C`, a `MyMenu*` function first entered when the
main menu appears), then picks Single Player -> Quick Race -> Easy -> first
track (Inferno Island) -> first character (Crash).  Every press waits until
the game has entered no new function for `--key-quiet` seconds; an A that
gets no reaction within `--key-retry` seconds is pressed again.  Then A is
held and the kart is steered, hops and fires items in a fixed pseudo-random
pattern.  It does not finish the race (it ends up against walls), so the
results screen needs `--play`.  With `--backend OGL --shots` a screenshot is
saved before every press and every 30 s of the race, to check the path.

| option | meaning |
|---|---|
| `--duration S` | seconds to run (default 300 for `--auto`, until exit for `--play`) |
| `--script "..."` | pad buttons pressed in order (`A B X Y Z START L R D_UP D_DOWN D_LEFT D_RIGHT`), or `UNTIL:<function>` (`rel:<.text offset>`, address or DOL name) |
| `--shots` | screenshots in `<out>/shots` (needs `--backend OGL`) |
| `--no-drive` | stop after the script instead of driving |
| `--key-quiet S` | quiet time before each press (default 3) |
| `--no-breakpoints` | PC sampling only: no entry coverage, no frame windows |
| `--round-every S` | seconds between frame windows (default 20 for `--auto`, 0 for `--play`) |
| `--rounds-after S` | first frame window time (default: 15 s into the race for `--auto`) |
| `--backend NAME` | video backend (default `Null` for `--auto`, `OGL` for `--play`) |

## Output

`<out>/samples.jsonl` - one record per sample, coverage hit, frame window,
pad press, VI counter and REL load address.  `<out>/report.md` and
`<out>/functions.tsv` - totals, bytes per module / subsystem / decomp state,
hot functions not yet decompiled (largest first), top functions by CPU, and
the frame windows.  Rebuild the report, or merge several runs (a function
counts as entered if any run entered it):

```sh
python3 tools/census/report.py <out> [<out2> ...] [--into DIR] [--hot-from S] [--hot-to S]
```

## Caveats

- "Never" is a statement about the scenario that was played, not about dead
  code: one race does not exercise other modes, tracks, characters, items or
  error paths.
- Sampling weights by CPU time; a function that runs often but briefly can
  rank below a long-running idle loop.  Entry coverage is exact, frequency
  is sampled.
- A frame window re-arms every function seen so far, so it stalls the game
  for several seconds while the JIT recompiles; keep `--round-every` well
  above that.
