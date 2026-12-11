# tools/census - execution census for Crash Nitro Kart (GCNE7D)

Which functions actually run in Dolphin, how often, and how many bytes per
subsystem / decomp state that represents.  The census samples the guest PC
through Dolphin's GDB stub and can additionally arm one-shot execute
breakpoints on every function entry for exact entry coverage.

## Requirements

- A plain-ISO copy of the game (an NKit image must be patched: the
  `"NKIT v01"` marker at offset `0x200` has to be zeroed in a *copy*, see
  `scripts/extract_iso.py`; never write into the original).
- Dolphin with GDB stub support (`Dolphin.General.GDBSocket` /
  `Dolphin.General.GDBPort`), on a machine with a PPC build.
- An X display for the game window (`--play`: your desktop; `--auto`:
  any Xvfb display), and `xdotool` for scripted input.

## One command while you play

```sh
tools/census/census.py --play --image "/path/to/Crash Nitro Kart (USA).iso"
```

This launches Dolphin with its own user directory (your Dolphin settings,
controllers, memory cards and save states are not touched), samples the
whole session while you play, logs every newly seen function live, and
writes a report when you close the game.

## Automated run

```sh
tools/census/census.py --auto --display :99 --backend Null \
    --image /path/to/game.iso --duration 240 --coverage --out /tmp/census
```

`--auto` scripts the boot -> menus -> race input sequence with xdotool.
`--coverage` runs a second pass with entry breakpoints after sampling.

## Output

`<out>/samples.jsonl` - one record per sample / coverage hit / REL load
address.  `<out>/report.md` - totals, bytes per module, per subsystem and
per decomp state, hot functions not yet decompiled, top functions, and a
"never observed" section.

## How it works

- Dolphin is started with `-C Dolphin.General.GDBSocket=<out>/gdb.sock`
  (Unix socket: the TCP stub stalls ~90 ms per reply on Nagle +
  delayed-ACK).  `--tcp` selects a port instead.
- The PC is sampled by interrupting the CPU, probing `p40` (the stub emits
  several stop replies per halt, so the probe reply is the authoritative
  PC) and continuing.
- `main.rel` is located by scanning guest RAM for its REL header at the
  load address - the header's section-info field is rewritten to
  `base + 0x4C` at runtime - so `symbols_rel.txt` (section-relative) can be
  mapped through the REL section table.
- Function sizes, unit ownership, subsystem ranges and decomp states come
  from `symbols*.txt`, `splits*.txt`, `docs/SUBSYSTEMS.md` and
  `configure.py`.

## Caveats

- "never observed" is a statement about the scenario that was played, not
  about dead code.  A run that only reaches one race does not exercise other
  modes, tracks, characters, items or error paths.
- Sampling weights by CPU time; a function that runs often but briefly can
  rank below a long-running idle loop.  Use `--coverage` for exact entry
  coverage.
- The scripted input sequence is tuned for the US release with the default
  GameCube pad mapping; `--keys` overrides it.
