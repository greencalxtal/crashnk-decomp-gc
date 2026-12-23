# tools/runtest - run the Equivalent units in Dolphin

Equivalent units (`docs/EQUIVALENT.md`) are hand-written C that does not
byte-match retail; the normal build links the retail object instead, so the
C never runs.  These tools build `main.dol` + `main.rel` with that C
(`configure.py --non-matching`), boot it in Dolphin, drive it to a race, and
bisect a failure down to the unit that causes it.  Results are recorded in
`docs/RUNTEST.md`.

## Setup

- An extracted copy of the disc (never the original image), made once:

  ```sh
  flatpak run --command=dolphin-tool \
      --filesystem=/var/tmp/cnk-rv --filesystem="$(dirname "$ISO")":ro \
      org.DolphinEmu.dolphin-emu extract -q -i "$ISO" -o /var/tmp/cnk-rv/disc-retail
  ```

  `run.py` makes a hard-link copy of it per run, with `sys/main.dol` and
  `files/main.rel` replaced (unlinked first, so the extracted tree is never
  written), and Dolphin boots the directory (`-e <disc>/sys/main.dol`).
- Dolphin (flatpak `org.DolphinEmu.dolphin-emu`, tested 2609b) and `Xvfb`;
  `ffmpeg` for `--shots`.  Each run has its own Dolphin user directory under
  its `--out`; the user's Dolphin settings, memory cards and save states are
  not touched.

## Build: `fastlink.py`

```sh
python3 configure.py --non-matching [--equiv-retail units.txt]
python3 tools/runtest/fastlink.py       # -> build/GCNE7D/fastlink/
python3 configure.py && ninja           # afterwards: back to matching
```

`mwld GC/2.7` needs 20+ minutes for the REL's ~7,100 objects.  `fastlink.py`
merges them with GNU `ld -r` first (same order) and lets mwld link the one
merged object with the module ldscript: about one second.  From the matching
objects it gives retail `main.rel` but for one extra null word at the end of
`.dtors`.  Its outputs go to `build/GCNE7D/fastlink/`, never over ninja's.

`--equiv-retail FILE` (configure.py) keeps the listed Equivalent units on
their retail object in a `--non-matching` build; this is what the bisection
toggles.

## Run: `run.py`

```sh
tools/runtest/run.py --build build/GCNE7D/fastlink --out /var/tmp/cnk-rv/runs/x --shots
```

The pad script is the census one (`tools/census`): A until the main menu,
Single Player -> Quick Race -> Easy -> first track -> Crash, then it holds A
and steers, hops and fires items for `--race-secs`.  Through the GDB stub:

| what | how |
|---|---|
| crash | breakpoints on `__OSUnhandledException`, `OSPanic`, `PPCHalt`; MMU emulation is on, so a bad access raises a DSI as on hardware.  The OSContext, a backtrace and the Equivalent units in it are recorded |
| hang | a heartbeat breakpoint on `VISetNextFrameBuffer` is armed every 2 s; armed and not hit for `--hang-secs` (90) is a hang, and the PCs it spins on are sampled |
| progress | milestones `rel_linked` (`Link`), `main_menu` (`fn_1_1C7A6C`), `track` (`fn_1_9F0C0`, race scene), `race` (`fn_1_247BC`, player input); `--goal` ends a passing run at one of them |
| coverage | a one-shot breakpoint on every function entry; `entered.txt` lists them with their unit and whether the unit is ours |

`result.json`: verdict (`pass`, `crash`, `hang`, `stuck` = scenario not
finished by `--timeout`, `error`), detail, milestones, and the Equivalent
units entered (`ours_entered_units`).  `dolphin-user/Logs/dolphin.log` has
the game's OSReport output.

Run the retail build the same way (`--all-retail`) for reference screenshots;
`/var/tmp/cnk-rv/build-retail` holds a copy of the matching outputs.

## Bisect: `unit_bisect.py`

```sh
tools/runtest/unit_bisect.py --out /var/tmp/cnk-rv/bisect1 \
    --from-run /var/tmp/cnk-rv/runs/x --goal main_menu
```

Every test reconfigures with `--equiv-retail` (the units not under test),
runs `fastlink.py` and `run.py`, and counts as failing when the verdict is in
`--fail-on` (crash, hang, stuck).  The candidates are the Equivalent units a
failing run entered (`--from-run`), a list (`--units`) or all of them; ddmin
narrows them to a minimal failing subset (`culprit.txt`), also when two
units only fail together.  `--keep FILE` links a known-good set from source
in every test.  Tests are cached in `tests.jsonl`, so an interrupted search
resumes.  It reconfigures the worktree: run `python3 configure.py` after it,
and do not edit sources while it runs.
