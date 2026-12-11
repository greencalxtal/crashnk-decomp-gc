# Execution census

Which functions of Crash Nitro Kart (GCNE7D) run, classified as **hot**
(entered in every measured frame window), **cold** (entered at least once) or
**never** (not entered in the scenario), with the bytes each class covers per
subsystem and per decomp state.  PLAN.md plan v3 item 1.

Tool: [`tools/census/`](../tools/census/README.md).  Raw records stay outside
the repository (addresses, names and counts are fine to commit; memory dumps
are not).

## Method

Dolphin 2609b (flatpak) runs the game on a private Xvfb display with its own
user directory, so the user's Dolphin settings, controllers, memory cards and
save states are untouched.  The PowerPC GDB stub is driven over a Unix socket
(`Dolphin.General.GDBSocket`: the TCP stub stalls ~90 ms per reply).

- **Entry coverage**: `Dolphin.Interface.DebugModeEnabled` makes the JIT check
  breakpoints, and a one-shot execute breakpoint is armed on every function
  entry of `main.dol` from the first instruction.  `OSLink` is one of them:
  its `r3` argument is the address `main.rel` was linked at, so every REL
  entry is armed at that point too.  A hit removes its breakpoint and records
  the function.
- **PC sampling**: between stops the CPU is interrupted and the PC read
  (`p40`), which weights functions by CPU time.
- **Frame windows**: every `--round-every` seconds the functions entered so
  far are armed again for one whole game frame, delimited by breakpoints on
  `VISetNextFrameBuffer`; a function entered in >= 90 % of the complete
  windows is hot.
- **Scripted input**: xdotool presses keys on the game window (Return =
  Start, x = A, z = B).  The sequence advances once the game stopped entering
  new functions (it waits for input), then the accelerator is held.

`main.rel` is relocated at run time; REL addresses below are `.text` offsets.

## Scenario

Automated run (`--auto`, 314 s of emulation): boot, title, main menu, and the
input sequence into the front end up to track loading.  It entered 10,166
functions and 44.8 % of the code bytes.  **It did not reach a running race or
the results screen** in this run: the samples after the menu are dominated by
the idle thread while the game loads (see "What the run did not exercise").
An earlier automated attempt did enter every race subsystem (kart physics,
AI, HUD, weapons, Havok) during track load, but stayed in a wait state.

A human session with `--play` (see the last section) is the way to cover the
race and the results screen; the command was verified end to end (launch,
sampling, clean exit, report) but not played by an agent.

## Totals

| module | KB | hot KB (fns) | cold KB (fns) | never KB (fns) | run |
|---|---|---|---|---|---|
| **all** | 4943.6 | 40.3 (155) | 2175.9 (10011) | 2727.4 (11883) | 44.8% |
| main.dol | 1923.2 | 32.7 (109) | 1116.3 (5559) | 774.2 (4385) | 59.7% |
| main.rel | 3020.4 | 7.6 (46) | 1059.6 (4452) | 1953.2 (7498) | 35.3% |

## By subsystem

REL rows follow `docs/SUBSYSTEMS.md` (in address order); DOL rows group
units by their top folder.

| subsystem | KB | hot KB (fns) | cold KB (fns) | never KB (fns) | run |
|---|---|---|---|---|---|
| dol: (no unit) | 1292.0 | 19.6 (58) | 691.6 (2308) | 580.8 (2086) | 55.0% |
| dol: ig | 319.5 | 0.2 (1) | 227.2 (1141) | 92.1 (678) | 71.2% |
| dol: main | 202.4 | 0.0 (2) | 143.1 (1951) | 59.3 (1440) | 70.7% |
| dol: runtime | 37.4 | 0.4 (3) | 27.5 (74) | 9.5 (32) | 74.5% |
| dol: sdk | 72.0 | 12.5 (45) | 27.0 (85) | 32.5 (149) | 54.9% |
| rel: Boot, shell, track loading, ghosts | 82.8 | 1.1 (4) | 55.2 (187) | 26.4 (191) | 68.1% |
| rel: Camera | 48.4 | 0.2 (4) | 11.3 (67) | 36.8 (101) | 23.9% |
| rel: Input and controls | 28.4 | 4.8 (21) | 9.2 (64) | 14.4 (122) | 49.3% |
| rel: Front end: menu logic, saves, network setup | 127.6 | 0.1 (1) | 24.5 (104) | 103.0 (430) | 19.3% |
| rel: Unidentified race code | 57.7 | 0.0 (0) | 1.3 (10) | 56.4 (109) | 2.3% |
| rel: AI tables and unidentified | 23.7 | 0.0 (0) | 11.0 (30) | 12.8 (70) | 46.2% |
| rel: Actor classes | 36.1 | 0.0 (0) | 14.1 (64) | 21.9 (42) | 39.2% |
| rel: AI difficulty | 29.8 | 0.0 (0) | 5.1 (53) | 24.7 (95) | 17.2% |
| rel: Game progression and unlocks | 55.2 | 0.0 (0) | 17.0 (111) | 38.3 (199) | 30.7% |
| rel: Kart physics | 89.6 | 0.0 (0) | 17.9 (58) | 71.6 (168) | 20.0% |
| rel: Obstacles, hazards, track events, animation | 45.0 | 0.0 (0) | 6.2 (53) | 38.8 (247) | 13.9% |
| rel: Game modes and scene dispatch | 50.1 | 0.1 (1) | 6.9 (37) | 43.1 (106) | 14.0% |
| rel: Weapons, items, power-ups | 170.1 | 0.0 (0) | 6.5 (99) | 163.6 (654) | 3.8% |
| rel: HUD | 122.7 | 0.0 (0) | 33.3 (95) | 89.5 (315) | 27.1% |
| rel: Game audio | 28.8 | 0.0 (0) | 8.1 (26) | 20.7 (82) | 28.2% |
| rel: HUD: speedometer, minimap, loading | 49.0 | 0.0 (0) | 12.5 (22) | 36.5 (101) | 25.5% |
| rel: Post-race screens and leaderboards | 126.6 | 0.0 (0) | 14.6 (20) | 112.1 (221) | 11.5% |
| rel: REL runtime and GBA link | 3.9 | 0.0 (0) | 1.8 (11) | 2.1 (16) | 46.1% |
| rel: VV core: errors, file systems, zlib, memory card | 265.7 | 1.0 (13) | 82.5 (265) | 182.1 (951) | 31.4% |
| rel: Level data and scene object classes | 126.8 | 0.0 (0) | 97.3 (527) | 29.5 (272) | 76.7% |
| rel: GUI (`MyMenu*`), front-end screens, cut-scenes | 241.2 | 0.0 (0) | 163.9 (642) | 77.3 (382) | 67.9% |
| rel: VV rendering, effects and sound classes | 374.0 | 0.3 (2) | 206.8 (1009) | 166.8 (849) | 55.4% |
| rel: Havok: serialisation | 22.1 | 0.0 (0) | 9.1 (58) | 13.0 (93) | 41.2% |
| rel: VV memory pool wrappers and video playback | 13.8 | 0.0 (0) | 7.6 (55) | 6.2 (63) | 55.1% |
| rel: Havok physics | 492.0 | 0.0 (0) | 106.2 (529) | 385.9 (1214) | 21.6% |
| rel: qhull | 203.0 | 0.0 (0) | 110.2 (148) | 92.9 (141) | 54.3% |
| rel: Unidentified | 106.2 | 0.0 (0) | 19.3 (108) | 86.9 (264) | 18.2% |

## By decomp state

| state | KB | hot KB (fns) | cold KB (fns) | never KB (fns) | run |
|---|---|---|---|---|---|
| not-decompiled | 3142.1 | 6.7 (41) | 1162.8 (6114) | 1972.6 (8468) | 37.2% |
| not-split | 1292.0 | 19.6 (58) | 691.6 (2308) | 580.8 (2086) | 55.0% |
| matched | 299.3 | 13.2 (53) | 187.3 (1122) | 98.9 (951) | 67.0% |
| equivalent | 210.2 | 0.9 (3) | 134.2 (467) | 75.1 (378) | 64.3% |

States come from `configure.py` (`Matching` / `Equivalent` /
`MatchingFor` / `NonMatching`); a unit not listed there is `not-decompiled`.

States come from `configure.py` (`Matching` / `Equivalent` / `MatchingFor` /
`NonMatching`); a unit not listed there is `not-decompiled`; DOL functions
with no unit in `splits.txt` are `not-split`.

## Hot functions not yet decompiled

99 functions, 26.2 KB, largest first.

| function | size | windows | CPU | subsystem | unit |
|---|---|---|---|---|---|
| fn_8016C3EC | 0x107c | 7/7 | 0.0% | dol: (no unit) | - |
| fn_80179ABC | 0x6fc | 7/7 | 0.0% | dol: (no unit) | - |
| fn_8009F170 | 0x538 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_22F00 | 0x51c | 7/7 | 0.0% | rel: Input and controls | auto/tu_022e7c.cpp |
| SPEC2_MakeStatus | 0x3f8 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_80174784 | 0x3ac | 7/7 | 0.0% | dol: (no unit) | - |
| PADTypeAndStatusCallback | 0x32c | 7/7 | 0.0% | dol: (no unit) | - |
| fn_80180B80 | 0x308 | 7/7 | 0.0% | dol: (no unit) | - |
| setFbbRegs | 0x2d4 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_80180584 | 0x298 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_8017A1B8 | 0x268 | 7/7 | 0.1% | dol: (no unit) | - |
| fn_1_21334 | 0x260 | 7/7 | 0.1% | rel: Input and controls | auto/tu_021334.cpp |
| InsertAlarm | 0x250 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_21040 | 0x24c | 7/7 | 0.0% | rel: Input and controls | auto/tu_020f50.cpp |
| fn_80171FD8 | 0x230 | 7/7 | 0.0% | dol: (no unit) | - |
| DecrementerExceptionCallback | 0x230 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_251A4 | 0x190 | 7/7 | 0.0% | rel: Input and controls | auto/tu_02513c.cpp |
| fn_80178F2C | 0x188 | 7/7 | 0.0% | dol: (no unit) | - |
| VIFlush | 0x130 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_2152B0 | 0x124 | 7/7 | 0.0% | rel: VV rendering, effects and sound classes | auto/tu_215128.cpp |
| fn_8016A280 | 0x120 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_67F8 | 0x11c | 7/7 | 0.0% | rel: Boot, shell, track loading, ghosts | auto/tu_0067f8.cpp |
| PADClamp | 0x114 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_25334 | 0x110 | 7/7 | 0.0% | rel: Input and controls | auto/tu_02513c.cpp |
| fn_80082780 | 0x10c | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_234EC | 0x108 | 7/7 | 0.0% | rel: Input and controls | auto/tu_022e7c.cpp |
| fn_1_13B468 | 0x108 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_13b304.cpp |
| fn_8009FA98 | 0x104 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_8017446C | 0x100 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_20F50 | 0xf0 | 7/7 | 0.0% | rel: Input and controls | auto/tu_020f50.cpp |
| fn_80082DE4 | 0xec | 7/7 | 0.0% | dol: (no unit) | - |
| SISetSamplingRate | 0xe4 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_801672C8 | 0xd0 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_2341C | 0xd0 | 7/7 | 0.0% | rel: Input and controls | auto/tu_022e7c.cpp |
| __fill_mem | 0xb8 | 7/7 | 0.2% | dol: (no unit) | - |
| fn_1_21670 | 0xb8 | 7/7 | 0.0% | rel: Input and controls | auto/tu_021670.cpp |
| fn_1_209B8 | 0xb0 | 7/7 | 0.0% | rel: Camera | auto/tu_0209b8.cpp |
| __AIDHandler | 0xac | 7/7 | 0.0% | dol: (no unit) | - |
| OSSetWirelessID | 0xac | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_25500 | 0x9c | 7/7 | 0.0% | rel: Input and controls | auto/tu_02513c.cpp |
| VIGetCurrentLine | 0x98 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_1689A0 | 0x98 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_16887c.cpp |
| AIInitDMA | 0x88 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_1213C | 0x88 | 7/7 | 0.0% | rel: Boot, shell, track loading, ghosts | auto/tu_01213c.cpp |
| fn_1_13F77C | 0x88 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_13f2a0.cpp |
| fn_800A0BF4 | 0x74 | 7/7 | 0.0% | dol: (no unit) | - |
| __AXServiceCallbackStack | 0x74 | 7/7 | 0.0% | dol: (no unit) | - |
| OSSetResetCallback | 0x74 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_8003CAAC | 0x70 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_23668 | 0x70 | 7/7 | 0.0% | rel: Input and controls | auto/tu_022e7c.cpp |
| fn_1_168CF4 | 0x70 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_16887c.cpp |
| VISetNextFrameBuffer | 0x6c | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_21A5C | 0x6c | 7/7 | 0.0% | rel: Input and controls | auto/tu_02197c.cpp |
| VIGetTvFormat | 0x68 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_801790B4 | 0x68 | 7/7 | 0.0% | dol: (no unit) | - |
| OSSetAlarm | 0x68 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_168C8C | 0x68 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_16887c.cpp |
| __OSGetSystemTime | 0x64 | 7/7 | 0.1% | dol: (no unit) | - |
| fn_80086574 | 0x60 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_25984 | 0x5c | 7/7 | 0.0% | rel: Input and controls | auto/tu_025984.cpp |
| __AXDSPResumeCallback | 0x58 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_8003C9AC | 0x54 | 7/7 | 0.0% | dol: (no unit) | - |
| VIWaitForRetrace | 0x54 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_23614 | 0x54 | 7/7 | 0.0% | rel: Input and controls | auto/tu_022e7c.cpp |
| memcpy | 0x50 | 7/7 | 0.7% | dol: (no unit) | - |
| DecrementerExceptionHandler | 0x50 | 7/7 | 0.0% | dol: (no unit) | - |
| __AXGetCurrentProfile | 0x48 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_168D64 | 0x48 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_16887c.cpp |
| fn_1_AD170 | 0x44 | 7/7 | 0.0% | rel: Game modes and scene dispatch | auto/tu_0acfd4.cpp |
| fn_1_169024 | 0x3c | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | auto/tu_169024.cpp |
| fn_1_4C3F8 | 0x38 | 7/7 | 0.0% | rel: Front end: menu logic, saves, network setup | auto/tu_04c3f8.cpp |
| fn_1_20E40 | 0x34 | 7/7 | 0.0% | rel: Input and controls | auto/tu_020dc4.cpp |
| memset | 0x30 | 7/7 | 0.0% | dol: (no unit) | - |
| DCFlushRange | 0x30 | 7/7 | 0.3% | dol: (no unit) | - |
| DCInvalidateRange | 0x2c | 7/7 | 0.2% | dol: (no unit) | - |
| SIRefreshSamplingRate | 0x24 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_21C8C | 0x24 | 7/7 | 0.0% | rel: Input and controls | rel/twins/t_021c68.cpp |
| fn_1_21648 | 0x20 | 7/7 | 0.0% | rel: Input and controls | rel/twins/t_021648.cpp |
| fn_1_235F4 | 0x20 | 7/7 | 0.0% | rel: Input and controls | auto/tu_022e7c.cpp |
| fn_1_1EEAE4 | 0x20 | 7/7 | 0.0% | rel: VV rendering, effects and sound classes | rel/twins/t_1eeae4.cpp |
| __AXPopCallbackStack | 0x1c | 7/7 | 0.0% | dol: (no unit) | - |
| fn_80177E98 | 0x18 | 7/7 | 0.0% | dol: (no unit) | - |
| OSGetTime | 0x18 | 7/7 | 0.0% | dol: (no unit) | - |
| DSPReadMailFromDSP | 0x18 | 7/7 | 0.0% | dol: (no unit) | - |
| DSPSendMailToDSP | 0x14 | 7/7 | 0.0% | dol: (no unit) | - |
| DSPCheckMailToDSP | 0x10 | 7/7 | 0.0% | dol: (no unit) | - |
| DSPCheckMailFromDSP | 0x10 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_2159C | 0x10 | 7/7 | 0.0% | rel: Input and controls | auto/tu_02159c.cpp |
| __AXGetPBs | 0xc | 7/7 | 0.0% | dol: main | main/twins/t_8017a420.cpp |
| fn_1_205F8 | 0xc | 7/7 | 0.0% | rel: Camera | rel/twins/t_0205f8.cpp |
| fn_1_20604 | 0xc | 7/7 | 0.0% | rel: Camera | rel/twins/t_0205f8.cpp |
| fn_1_168864 | 0xc | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | rel/twins/t_168864.cpp |
| fn_1_168870 | 0xc | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | rel/twins/t_168864.cpp |
| fn_800A07A0 | 0x8 | 7/7 | 0.0% | dol: (no unit) | - |
| PPCMtdec | 0x8 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_80179AB4 | 0x8 | 7/7 | 0.0% | dol: (no unit) | - |
| fn_1_20DBC | 0x8 | 7/7 | 0.0% | rel: Input and controls | rel/twins/t_020dbc.cpp |
| fn_1_13E12C | 0x8 | 7/7 | 0.0% | rel: VV core: errors, file systems, zlib, memory card | rel/twins/t_13e12c.cpp |
| fn_800A079C | 0x4 | 7/7 | 0.0% | dol: main | main/twins/t_800a079c.cpp |

## Top functions by CPU time (PC samples)

| function | size | samples | CPU | class | subsystem | state |
|---|---|---|---|---|---|---|
| SelectThread | 0x228 | 9297 | 46.0% | hot | dol: sdk | matched |
| fn_801B00B0 | 0x388 | 1020 | 5.0% | cold | dol: (no unit) | not-split |
| OSDisableInterrupts | 0x14 | 504 | 2.5% | hot | dol: sdk | matched |
| fn_801BD824 | 0x4498 | 418 | 2.1% | cold | dol: (no unit) | not-split |
| fn_801C1CBC | 0x4230 | 406 | 2.0% | cold | dol: (no unit) | not-split |
| fn_801E5040 | 0x2a8 | 387 | 1.9% | cold | dol: (no unit) | not-split |
| fn_801CA0F4 | 0x22c | 318 | 1.6% | cold | dol: (no unit) | not-split |
| fn_801BCA5C | 0x3f8 | 265 | 1.3% | cold | dol: (no unit) | not-split |
| fn_801BCE54 | 0x27c | 254 | 1.3% | cold | dol: (no unit) | not-split |
| __div2i | 0x138 | 244 | 1.2% | hot | dol: runtime | matched |
| fn_1_13EF18 | 0x1d0 | 161 | 0.8% | cold | rel: VV core: errors, file systems, zlib, memory card | not-decompiled |
| fn_1_13F3BC | 0xb4 | 147 | 0.7% | cold | rel: VV core: errors, file systems, zlib, memory card | not-decompiled |
| memcpy | 0x50 | 142 | 0.7% | hot | dol: (no unit) | not-split |
| fn_801B85A0 | 0x130 | 142 | 0.7% | cold | dol: (no unit) | not-split |
| fn_801BD0D0 | 0x188 | 139 | 0.7% | cold | dol: (no unit) | not-split |
| fn_801CA790 | 0x4c0 | 132 | 0.7% | cold | dol: (no unit) | not-split |
| fn_801CA320 | 0x470 | 123 | 0.6% | cold | dol: (no unit) | not-split |
| fn_801BD498 | 0x17c | 122 | 0.6% | cold | dol: (no unit) | not-split |
| fn_801B40F4 | 0x614 | 115 | 0.6% | cold | dol: (no unit) | not-split |
| fn_801B4708 | 0x19c | 106 | 0.5% | cold | dol: (no unit) | not-split |

## What the run did not exercise

"Never" means never in this scenario, not unused.  This run did not exercise:
a running race (only track loading), the results screen, other game modes
(arcade, battle, time trial, adventure), other tracks, characters, items and
error paths.  The frame windows before the race also classify mostly SDK and
menu code as hot, not gameplay code.

## Playing a full session yourself

One command; boot, a menu or two, one full race, the results screen, then
close Dolphin (the report is written when Dolphin exits):

```sh
tools/census/census.py --play --image "/mnt/linux_games/roms/gamecube/Crash Nitro Kart (USA)/Crash Nitro Kart (USA).nkit.iso"
```

The NKit image is accepted (`SkipNKitWarning`).  Use `--backend OGL` on a
desktop (the default for `--play`).  The terminal logs every newly entered
function live.  Add `--no-breakpoints` for pure PC sampling if input feels
laggy.

## Library or game code: classification of the hot and high-CPU functions (2026-12-11)

Method: a function is **library** when it sits in a contiguous block whose
neighbours are named library functions of one vendor, when it reads that
vendor's own data or version strings, and when its only external calls are
C/C++ runtime helpers. It is **game code** when its neighbours and callees are
game/engine symbols. Addresses are DOL virtual addresses, or REL `.text`
offsets.

### CRI middleware: DOL 0x801AF290..0x801E6100 - library

Functions classified (the cold rows of "Top functions by CPU time" plus their
neighbours): `fn_801B00B0`, `fn_801B40F4`, `fn_801B4708`, `fn_801B85A0`,
`fn_801BCA5C`, `fn_801BCE54`, `fn_801BD0D0`, `fn_801BD498`, `fn_801BD824`,
`fn_801C1CBC`, `fn_801CA0F4`, `fn_801CA320`, `fn_801CA790`, `fn_801E5040`.

Why:

- The `.rodata` at 0x801EB8A8 holds `CRI MPS/GC Ver.1.669 Build:May 9 2003`;
  `fn_801B00B0` loads the int-to-double magic and 1.0 constants at
  0x801EB890/0x801EB898 immediately before that string.
- The block lies between named CRI audio code (`ADXT_*`, `ADXF_*`, `cvFs*`,
  `SFX_CnvFrmYUV422`, ending at 0x801AF1E8) and named CRI SFD movie-player
  code (`mwPly*`, `mwSfd*`, `MWSFD_*`, from 0x801DE68C to 0x801E4018); the
  tail rows up to `Hu_IsStub` (0x801E60E8) are CRI as well.
- The only external calls in the block are `memcpy`, `memset` and `__div2i`.
  The large functions are a bitstream/Huffman decoder (`fn_801C1CBC` reads a
  32-bit bit buffer, indexes the nibble table at `r4+0x2C` and rebuilds
  symbols) and a double accumulator (`fn_801BD824` stores 32 doubles into a
  structure, then decodes a bitstream): typical codec internals.
- No game or engine symbol references any of them.

### Dolphin SDK / runtime - library

- `SelectThread`, `OSDisableInterrupts`: named SDK, already matched.
- `fn_80180584`, `fn_80180B80`: between `OSSetResetCallback` /
  `WriteSramCallback` and `__OSLockSramEx` / `__OSUnlockSram` - SRAM and reset
  code.
- `fn_80082780`, `fn_80082DE4`: call `SIReadSteering` and walk the four
  channels with a 0x1248-byte stride over `lbl_80234500` - SI/PAD input.
- `fn_80177E98`: immediately before `__AXServiceCallbackStack` - AX.
- `memcpy`, `memset`, `__div2i`: MSL/runtime, already matched or library.
- `fn_80086574`: library (previous round).

### Game code

- REL `fn_1_13EF18`, `fn_1_13F3BC`: VV core file-system code (the subsystem of
  `docs/SUBSYSTEMS.md`), not a third-party library.
- The hot REL rows (input, camera, HUD, VV rendering) are game code; they are
  covered by the equivalent units in `docs/EQUIVALENT.md`.
