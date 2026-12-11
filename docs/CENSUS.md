# Execution census

Which functions of Crash Nitro Kart (GCNE7D) run in Dolphin, classified as
**hot** (entered in every measured frame of a race), **cold** (entered at
least once, not hot) or **never** (not entered in the scenario), with the
bytes per subsystem and per decomp state.  PLAN.md plan v3 item 1.

Tool and usage: [`tools/census/`](../tools/census/README.md).  Raw records
stay outside the repository; only addresses, names and counts are here.
REL addresses are `.text` offsets (`fn_1_<offset>`); `main.rel` loaded at
`0x803EF000` (`.text` at `0x803EF0FC`) in every run.

## Method

Dolphin 2609b (flatpak) runs the NKit image on a private Xvfb display, Null
video backend (the `play` run: OGL on the user's screen), with its own user
directory (the user's Dolphin settings,
memory cards and save states are not touched).  The tool drives Dolphin's
PowerPC GDB stub over a Unix socket:

- **Entry coverage** (exact): `Interface.DebugModeEnabled` makes the JIT
  check breakpoints; a one-shot breakpoint sits on every sized function entry
  of `main.dol` from the first instruction, and on every `main.rel` entry from
  `Link` (`r3` = REL module header) on.  A hit records the function and
  removes the breakpoint.
- **PC sampling** (CPU weight): between stops the CPU is interrupted and the
  PC read, ~130 samples per second.
- **Frame windows** (hot): every 20 s of the race, all functions entered so
  far are armed again for one whole game frame, delimited on
  `VISetNextFrameBuffer`.  Hot = entered in >= 90 % of the 33 race windows.
- **Input**: pad 1 is Dolphin's Pipe input device (a FIFO), so no window
  focus is needed.  The script presses A until a main-menu function
  (`fn_1_1C7A6C`) runs, then Single Player -> Quick Race -> Easy -> Inferno
  Island -> Crash, then holds A and steers, hops (R) and fires items (X, Y,
  L) in a fixed pseudo-random pattern, braking (B) now and then.  Screenshots
  of a test run (`--backend OGL --shots`) confirmed every menu step and the
  race.
- **Speed**: the VI retrace counter shows the game at 100-135 % of real
  time during the race (breakpoints only cost while new code is compiled:
  boot and first entries to a screen run at 1-50 %).

## Scenario

Two automated runs and one played by hand, merged
(`report.py final demo play --into merged`):

| run | what it covers | length | entered |
|---|---|---|---|
| `final` | boot, logos, title, intro, "save options" (saves to a fresh card in the run's own directory), main menu, Single Player -> Quick Race -> Easy -> Inferno Island -> Crash, then 18 minutes of the race (the kart bumps along walls; a screenshot-checked test run was still on lap 1 after 5 minutes, with one item crate picked up) | 1,200 s | 12,499 functions |
| `demo` | no input: boot, title, the attract-mode DEMO race (another track, every kart AI-driven, ~60 s) and back to the title | 360 s | 11,771 functions |
| `play` | `--play`, OGL backend, a human with a pad: boot to the menus, one race played to the end, the results screen (first reached ~390 s in), then back to the menus | 570 s | 12,946 functions |

Together: 13,459 functions entered, 66.0 % of the code bytes.  Hot comes
from the 33 frame windows of the `final` race only (a `--play` run takes no
frame windows); the `play` run adds coverage: 630 functions (198 KB) that
neither automated run entered, mostly HUD (41 KB), weapons and items
(37 KB), post-race screens (35 KB) and game-mode dispatch (17 KB).

## Totals

| module | KB | hot KB (fns) | cold KB (fns) | never KB (fns) | run |
|---|---|---|---|---|---|
| **all** | 4943.6 | 330.9 (1000) | 2931.6 (12459) | 1681.1 (8590) | 66.0% |
| main.dol | 1923.2 | 141.4 (512) | 1092.5 (5545) | 689.3 (3996) | 64.2% |
| main.rel | 3020.4 | 189.5 (488) | 1839.1 (6914) | 991.8 (4594) | 67.2% |

## By subsystem

REL rows follow [`SUBSYSTEMS.md`](SUBSYSTEMS.md) (address order; the three
"Unidentified" rows carry their start offset).  DOL rows group units by
their top folder; `(no unit)` is DOL code not split into units yet.

| subsystem | KB | hot KB (fns) | cold KB (fns) | never KB (fns) | run |
|---|---|---|---|---|---|
| dol: (no unit) | 1292.0 | 119.1 (361) | 658.3 (2258) | 514.7 (1833) | 60.2% |
| dol: ig | 319.5 | 4.4 (36) | 227.0 (1137) | 88.1 (647) | 72.4% |
| dol: main | 202.4 | 0.9 (43) | 144.6 (1970) | 56.8 (1380) | 71.9% |
| dol: runtime | 37.4 | 4.5 (25) | 24.1 (55) | 8.8 (29) | 76.5% |
| dol: sdk | 72.0 | 12.5 (47) | 38.5 (125) | 20.9 (107) | 70.9% |
| rel: Boot, shell, track loading, ghosts | 82.8 | 7.1 (15) | 57.5 (231) | 18.2 (136) | 78.0% |
| rel: Camera | 48.4 | 0.8 (9) | 46.5 (155) | 1.1 (8) | 97.7% |
| rel: Input and controls | 28.4 | 9.5 (45) | 13.5 (91) | 5.3 (71) | 81.1% |
| rel: Unidentified (027E34) | 65.5 | 4.2 (14) | 55.2 (164) | 6.1 (47) | 90.7% |
| rel: Front end: menu logic, saves, network setup | 127.6 | 13.2 (51) | 78.6 (299) | 35.8 (185) | 71.9% |
| rel: Unidentified race code | 57.7 | 28.6 (35) | 23.4 (52) | 5.6 (32) | 90.3% |
| rel: AI tables and unidentified | 23.7 | 1.2 (16) | 14.1 (42) | 8.5 (42) | 64.1% |
| rel: Actor classes | 36.1 | 3.3 (2) | 29.8 (84) | 3.0 (20) | 91.6% |
| rel: AI difficulty | 29.8 | 0.9 (1) | 25.9 (126) | 2.9 (21) | 90.1% |
| rel: Game progression and unlocks | 55.2 | 4.2 (20) | 34.0 (172) | 17.0 (118) | 69.2% |
| rel: Kart physics | 89.6 | 6.3 (9) | 70.8 (160) | 12.5 (57) | 86.1% |
| rel: Obstacles, hazards, track events, animation | 45.0 | 1.6 (5) | 9.6 (71) | 33.8 (224) | 24.9% |
| rel: Game modes and scene dispatch | 50.1 | 3.4 (5) | 24.6 (94) | 22.1 (45) | 55.9% |
| rel: Weapons, items, power-ups | 170.1 | 20.8 (21) | 80.7 (361) | 68.6 (371) | 59.7% |
| rel: HUD | 122.7 | 11.9 (22) | 89.8 (272) | 21.0 (116) | 82.9% |
| rel: Game audio | 28.8 | 2.8 (8) | 22.4 (82) | 3.6 (18) | 87.6% |
| rel: HUD: speedometer, minimap, loading | 49.0 | 5.2 (3) | 31.5 (72) | 12.4 (48) | 74.7% |
| rel: Post-race screens and leaderboards | 126.6 | 0.0 (0) | 52.8 (84) | 73.9 (157) | 41.7% |
| rel: REL runtime and GBA link | 3.9 | 0.0 (0) | 2.8 (13) | 1.1 (14) | 70.8% |
| rel: VV core: errors, file systems, zlib, memory card | 265.7 | 8.7 (45) | 145.6 (579) | 111.4 (605) | 58.1% |
| rel: Level data and scene object classes | 126.8 | 8.2 (15) | 102.6 (546) | 16.0 (238) | 87.4% |
| rel: GUI (`MyMenu*`), front-end screens, cut-scenes | 241.2 | 0.0 (2) | 217.1 (780) | 24.1 (242) | 90.0% |
| rel: VV rendering, effects and sound classes | 374.0 | 29.9 (87) | 268.2 (1266) | 75.9 (507) | 79.7% |
| rel: Unidentified (2322C0) | 19.5 | 0.9 (3) | 15.4 (73) | 3.2 (24) | 83.8% |
| rel: Havok: serialisation | 22.1 | 1.8 (6) | 12.9 (79) | 7.5 (66) | 66.3% |
| rel: VV memory pool wrappers and video playback | 13.8 | 0.0 (0) | 11.0 (69) | 2.8 (49) | 79.7% |
| rel: Havok physics | 492.0 | 13.4 (44) | 183.8 (722) | 294.9 (977) | 40.1% |
| rel: qhull | 203.0 | 0.0 (0) | 111.8 (155) | 91.2 (134) | 55.1% |
| rel: Unidentified (2EDC64) | 21.3 | 1.7 (5) | 7.2 (20) | 12.4 (22) | 41.8% |

Reading the table: the front end, GUI, level data and rendering classes run
almost entirely; Post-race screens (109 KB never) are the results and
leaderboard code this scenario does not reach.  Havok (295 KB never), the
weapons (105 KB never) and the obstacles (34 KB never) depend on what the
race meets: one track and few item pickups.

## By decomp state

| state | KB | hot KB (fns) | cold KB (fns) | never KB (fns) | run |
|---|---|---|---|---|---|
| not-decompiled | 3142.1 | 187.4 (495) | 1937.4 (8498) | 1017.3 (5630) | 67.6% |
| not-split | 1292.0 | 119.1 (361) | 658.3 (2258) | 514.7 (1833) | 60.2% |
| matched | 299.3 | 18.6 (111) | 200.7 (1219) | 80.0 (796) | 73.3% |
| equivalent | 210.2 | 5.9 (33) | 135.2 (484) | 69.1 (331) | 67.1% |

States come from `configure.py` (`Matching` = matched, `Equivalent`,
`MatchingFor`, `NonMatching` = not-decompiled); `not-split` is DOL code with
no unit.  Of the 331 KB that run every frame, 24.5 KB (144 functions) is
decompiled.

## Hot functions not yet decompiled

856 functions, 306.4 KB (not-decompiled + not-split).  Per subsystem:

| subsystem | hot, not decompiled KB (fns) |
|---|---|
| dol: (no unit) | 119.1 (361) |
| rel: VV rendering, effects and sound classes | 29.0 (76) |
| rel: Unidentified race code | 28.6 (35) |
| rel: Weapons, items, power-ups | 20.8 (20) |
| rel: Havok physics | 13.4 (43) |
| rel: Front end: menu logic, saves, network setup | 13.2 (51) |
| rel: HUD | 11.9 (21) |
| rel: Input and controls | 9.4 (43) |
| rel: VV core: errors, file systems, zlib, memory card | 8.5 (39) |
| rel: Level data and scene object classes | 8.2 (15) |
| rel: Kart physics | 6.3 (9) |
| rel: Boot, shell, track loading, ghosts | 5.8 (10) |
| rel: HUD: speedometer, minimap, loading | 5.2 (3) |
| rel: Game progression and unlocks | 4.2 (18) |
| rel: Unidentified (027E34) | 4.0 (12) |
| rel: Game modes and scene dispatch | 3.4 (5) |
| rel: Actor classes | 3.3 (2) |
| rel: Game audio | 2.8 (8) |
| rel: Havok: serialisation | 1.8 (6) |
| rel: Unidentified (2EDC64) | 1.7 (5) |
| rel: Obstacles, hazards, track events, animation | 1.5 (4) |
| rel: AI tables and unidentified | 1.1 (15) |
| rel: Unidentified (2322C0) | 0.9 (3) |
| rel: AI difficulty | 0.9 (1) |
| dol: main | 0.9 (43) |
| rel: Camera | 0.8 (7) |
| rel: GUI (`MyMenu*`), front-end screens, cut-scenes | 0.0 (1) |

The 60 largest (the full list, with per-function window counts and PC
samples, is `functions.tsv` of a run: `class` = hot, `state` not matched or
equivalent):

| function | address | size | windows | subsystem | unit |
|---|---|---|---|---|---|
| `fn_800B4F90` | 0x800B4F90 | 0x3c30 | 32/33 | dol: (no unit) | - |
| `fn_1_5D6C8` | rel .text+0x5d6c8 | 0x21f0 | 31/33 | rel: Unidentified race code | `auto/tu_05b378.cpp` |
| `fn_800E6714` | 0x800E6714 | 0x1174 | 32/33 | dol: (no unit) | - |
| `fn_1_12A0` | rel .text+0x12a0 | 0x10e4 | 32/33 | rel: Boot, shell, track loading, ghosts | `auto/tu_0012a0.cpp` |
| `fn_1_184BC8` | rel .text+0x184bc8 | 0x10b8 | 31/33 | rel: Level data and scene object classes | `auto/tu_18356c.cpp` |
| `fn_8016C3EC` | 0x8016C3EC | 0x107c | 33/33 | dol: (no unit) | - |
| `fn_800E205C` | 0x800E205C | 0xe30 | 31/33 | dol: (no unit) | - |
| `fn_1_111718` | rel .text+0x111718 | 0xe2c | 31/33 | rel: HUD: speedometer, minimap, loading | `auto/tu_110ac8.cpp` |
| `fn_1_CCACC` | rel .text+0xccacc | 0xd34 | 31/33 | rel: Weapons, items, power-ups | `auto/tu_0cc280.cpp` |
| `fn_1_BF104` | rel .text+0xbf104 | 0xcd4 | 31/33 | rel: Weapons, items, power-ups | `auto/tu_0bed94.cpp` |
| `fn_8010D2B8` | 0x8010D2B8 | 0xbe0 | 31/33 | dol: (no unit) | - |
| `fn_1_AD258` | rel .text+0xad258 | 0xb60 | 31/33 | rel: Game modes and scene dispatch | `auto/tu_0ad258.cpp` |
| `fn_800ED200` | 0x800ED200 | 0xab8 | 31/33 | dol: (no unit) | - |
| `fn_1_2DF48` | rel .text+0x2df48 | 0xa90 | 31/33 | rel: Unidentified (027E34) | `auto/tu_02dd7c.cpp` |
| `fn_1_8BC78` | rel .text+0x8bc78 | 0xa14 | 30/33 | rel: Kart physics | `auto/tu_08afa0.cpp` |
| `fn_1_5BD04` | rel .text+0x5bd04 | 0x9f8 | 31/33 | rel: Unidentified race code | `auto/tu_05b378.cpp` |
| `fn_1_CDD90` | rel .text+0xcdd90 | 0x9b4 | 31/33 | rel: Weapons, items, power-ups | `auto/tu_0cc280.cpp` |
| `fn_8012A3B8` | 0x8012A3B8 | 0x9a4 | 32/33 | dol: (no unit) | - |
| `fn_800B461C` | 0x800B461C | 0x96c | 32/33 | dol: (no unit) | - |
| `fn_1_1E4830` | rel .text+0x1e4830 | 0x918 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_1e4830.cpp` |
| `fn_1_1D6858` | rel .text+0x1d6858 | 0x8f4 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_1d6858.cpp` |
| `fn_1_1EDC44` | rel .text+0x1edc44 | 0x844 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_1edc44.cpp` |
| `fn_1_7194C` | rel .text+0x7194c | 0x7fc | 31/33 | rel: Actor classes | `auto/tu_0718a0.cpp` |
| `fn_1_FB8B4` | rel .text+0xfb8b4 | 0x7d8 | 31/33 | rel: HUD | `auto/tu_0fb228.cpp` |
| `fn_1_C16EC` | rel .text+0xc16ec | 0x7b8 | 31/33 | rel: Weapons, items, power-ups | `auto/tu_0c16ec.cpp` |
| `__pformatter` | 0x800797A0 | 0x774 | 32/33 | dol: (no unit) | - |
| `fn_1_1F5004` | rel .text+0x1f5004 | 0x764 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_1f4bec.cpp` |
| `fn_1_81EC4` | rel .text+0x81ec4 | 0x754 | 31/33 | rel: Game progression and unlocks | `auto/tu_081ec4.cpp` |
| `fn_1_CE744` | rel .text+0xce744 | 0x754 | 31/33 | rel: Weapons, items, power-ups | `auto/tu_0cc280.cpp` |
| `fn_1_21736C` | rel .text+0x21736c | 0x720 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_216fd8.cpp` |
| `fn_80179ABC` | 0x80179ABC | 0x6fc | 33/33 | dol: (no unit) | - |
| `fn_1_3BAEC` | rel .text+0x3baec | 0x6fc | 31/33 | rel: Front end: menu logic, saves, network setup | `auto/tu_03baec.cpp` |
| `fn_1_294798` | rel .text+0x294798 | 0x6c4 | 30/33 | rel: Havok physics | `auto/tu_294184.cpp` |
| `fn_800FE118` | 0x800FE118 | 0x5cc | 32/33 | dol: (no unit) | - |
| `fn_1_48BC4` | rel .text+0x48bc4 | 0x5c8 | 31/33 | rel: Front end: menu logic, saves, network setup | `auto/tu_048a94.cpp` |
| `fn_1_606D0` | rel .text+0x606d0 | 0x59c | 31/33 | rel: Unidentified race code | `auto/tu_05b378.cpp` |
| `fn_1_639E4` | rel .text+0x639e4 | 0x588 | 31/33 | rel: Unidentified race code | `auto/tu_0616a4.cpp` |
| `fn_1_C009C` | rel .text+0xc009c | 0x568 | 31/33 | rel: Weapons, items, power-ups | `auto/tu_0bed94.cpp` |
| `fn_80129768` | 0x80129768 | 0x540 | 32/33 | dol: (no unit) | - |
| `fn_8009F170` | 0x8009F170 | 0x538 | 33/33 | dol: (no unit) | - |
| `fn_1_53D84` | rel .text+0x53d84 | 0x538 | 31/33 | rel: Front end: menu logic, saves, network setup | `auto/tu_0530b8.cpp` |
| `fn_1_5CDEC` | rel .text+0x5cdec | 0x538 | 31/33 | rel: Unidentified race code | `auto/tu_05b378.cpp` |
| `fn_1_2A8C28` | rel .text+0x2a8c28 | 0x538 | 30/33 | rel: Havok physics | `auto/tu_2a8be4.cpp` |
| `fn_1_73A68` | rel .text+0x73a68 | 0x530 | 31/33 | rel: Actor classes | `auto/tu_0739cc.cpp` |
| `fn_800EDCB8` | 0x800EDCB8 | 0x524 | 31/33 | dol: (no unit) | - |
| `fn_1_EBD24` | rel .text+0xebd24 | 0x520 | 31/33 | rel: HUD | `auto/tu_0ea9ac.cpp` |
| `fn_1_22F00` | rel .text+0x22f00 | 0x51c | 33/33 | rel: Input and controls | `auto/tu_022e7c.cpp` |
| `fn_1_9F420` | rel .text+0x9f420 | 0x50c | 31/33 | rel: Kart physics | `auto/tu_09ede4.cpp` |
| `parse_format` | 0x8007AF60 | 0x504 | 32/33 | dol: (no unit) | - |
| `fn_1_569D8` | rel .text+0x569d8 | 0x504 | 31/33 | rel: Front end: menu logic, saves, network setup | `auto/tu_0530b8.cpp` |
| `fn_1_2282AC` | rel .text+0x2282ac | 0x4f0 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_2282ac.cpp` |
| `fn_1_1DBD08` | rel .text+0x1dbd08 | 0x4c8 | 31/33 | rel: VV rendering, effects and sound classes | `auto/tu_1dba08.cpp` |
| `fn_8012AF7C` | 0x8012AF7C | 0x4c4 | 32/33 | dol: (no unit) | - |
| `fn_1_5AA48` | rel .text+0x5aa48 | 0x4a8 | 31/33 | rel: Unidentified race code | `auto/tu_059fb8.cpp` |
| `fn_1_9A54C` | rel .text+0x9a54c | 0x4a8 | 30/33 | rel: Kart physics | `auto/tu_09a54c.cpp` |
| `fn_801329B4` | 0x801329B4 | 0x49c | 31/33 | dol: (no unit) | - |
| `fn_1_AB4F8` | rel .text+0xab4f8 | 0x47c | 31/33 | rel: Obstacles, hazards, track events, animation | `auto/tu_0a9fc4.cpp` |
| `fn_1_16C1C8` | rel .text+0x16c1c8 | 0x458 | 33/33 | rel: VV core: errors, file systems, zlib, memory card | `auto/tu_16bf0c.cpp` |
| `fn_800A69EC` | 0x800A69EC | 0x450 | 31/33 | dol: (no unit) | - |
| `fn_1_239D38` | rel .text+0x239d38 | 0x44c | 30/33 | rel: Havok: serialisation | `auto/tu_239bf8.cpp` |

## Top functions by CPU time

PC samples over the three runs (313,298).  `SelectThread` is the OS idle loop:
at full speed the game waits for the next retrace most of the time.

| function | size | samples | CPU | class | subsystem | state |
|---|---|---|---|---|---|---|
| SelectThread | 0x228 | 205464 | 65.6% | hot | dol: sdk | matched |
| fn_800B4F90 | 0x3c30 | 7977 | 2.5% | hot | dol: (no unit) | not-split |
| fn_800B4188 | 0xfc | 6796 | 2.2% | hot | dol: (no unit) | not-split |
| fn_800B4368 | 0x8c | 3916 | 1.2% | hot | dol: (no unit) | not-split |
| fn_801B00B0 | 0x388 | 3569 | 1.1% | cold | dol: (no unit) | not-split |
| fn_800B4284 | 0x8c | 2269 | 0.7% | hot | dol: (no unit) | not-split |
| fn_800E6714 | 0x1174 | 1752 | 0.6% | hot | dol: (no unit) | not-split |
| fn_8010D2B8 | 0xbe0 | 1676 | 0.5% | hot | dol: (no unit) | not-split |
| OSDisableInterrupts | 0x14 | 1639 | 0.5% | hot | dol: sdk | matched |
| DCFlushRange | 0x30 | 1629 | 0.5% | hot | dol: (no unit) | not-split |
| fn_801BD824 | 0x4498 | 1575 | 0.5% | cold | dol: (no unit) | not-split |
| fn_800F61D0 | 0x9c | 1488 | 0.5% | hot | dol: (no unit) | not-split |
| fn_1_13F3BC | 0xb4 | 1397 | 0.4% | cold | rel: VV core: errors, file systems, zlib, memory card | not-decompiled |
| fn_801C1CBC | 0x4230 | 1376 | 0.4% | cold | dol: (no unit) | not-split |
| fn_1_13EF18 | 0x1d0 | 1228 | 0.4% | cold | rel: VV core: errors, file systems, zlib, memory card | not-decompiled |
| fn_801BCA5C | 0x3f8 | 1146 | 0.4% | cold | dol: (no unit) | not-split |
| fn_800B461C | 0x96c | 1111 | 0.4% | hot | dol: (no unit) | not-split |
| fn_801CA0F4 | 0x22c | 1091 | 0.3% | cold | dol: (no unit) | not-split |
| fn_800B3740 | 0x1e8 | 1045 | 0.3% | hot | dol: (no unit) | not-split |
| fn_8003D81C | 0xe4 | 1039 | 0.3% | hot | dol: (no unit) | not-split |
| fn_801E5040 | 0x2a8 | 962 | 0.3% | cold | dol: (no unit) | not-split |
| fn_8010DE98 | 0x194 | 942 | 0.3% | hot | dol: (no unit) | not-split |
| fn_801BCE54 | 0x27c | 913 | 0.3% | cold | dol: (no unit) | not-split |
| fn_8018F18C | 0xf0 | 885 | 0.3% | hot | dol: (no unit) | not-split |
| memcpy | 0x50 | 850 | 0.3% | hot | dol: (no unit) | not-split |

## What was not exercised

- **Most of the post-race code**: one results screen ran (the `play`
  run), but leaderboards, records, cup standings and unlock screens did
  not; "Post-race screens and leaderboards" is still 58 % never.
- **Other modes and screens**: Adventure, Team Race, Cup, time trials and
  ghosts, Multiplayer (split screen), Best Times, Options, Extras, the GBA
  link.
- **Other tracks and characters**: Inferno Island with Crash, the demo
  track and the track of the `play` race; most tracks and karts never load.
- **Most items and hazards**: weapons are 40 % never and obstacles and
  track events 75 % never: each track uses only its own hazards.
- **Error paths**: disc errors, memory card errors (one save on a fresh
  card did run), resets.
- **Hot is per scenario**: "hot" means every frame of a race; menu-only
  per-frame code is cold here.  The 90 % threshold allows a function to miss
  3 of 33 windows (some code alternates frames).

## Reproducing the runs

The `play` run: one command, played by a human with their own pad mapping
(copied read only; nothing in the user's Dolphin directory changes):

```sh
tools/census/census.py --play --image "/mnt/linux_games/roms/gamecube/Crash Nitro Kart (USA)/Crash Nitro Kart (USA).nkit.iso" --out /var/tmp/cnk-census/play
```

Play one full race to the results screen (any mode), then close Dolphin.
Merge with the automated runs and rebuild this document's tables:

```sh
python3 tools/census/report.py /var/tmp/cnk-census/final /var/tmp/cnk-census/demo /var/tmp/cnk-census/play --into /var/tmp/cnk-census/merged
```

The automated runs:

```sh
tools/census/census.py --auto --image <image> --out /var/tmp/cnk-census/final --duration 1200
tools/census/census.py --auto --image <image> --out /var/tmp/cnk-census/demo --duration 360 --script "" --no-drive --round-every 0
```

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

## zlib 1.1.3: replace with zlib in the port

The block `auto/tu_13f804` (REL `.text` 0x13F804..0x1448E8, 35 functions,
0x50E4 bytes) is zlib 1.1.3, not game code: its state tables sit at `.data`
0x1B398 and 0x1C7A0 and its error strings `"invalid distance code"` /
`"invalid literal/length code"` at `.data` 0x1B460/0x1B47C. The two inflate
jumptables at `.data` 0x1B434 and 0x1B494 point into `fn_1_141A78` (0xDC4,
inflate) and `fn_1_1429A8` (0x93C, the fast code/length decoder).
Do not decompile it: the port links the public zlib 1.1.3 (or a current zlib)
instead. Functions, for the record:

| function | address | size |
|---|---|---|
| `fn_1_13F804` | 0x13F804 | 0x2C |
| `fn_1_13F830` | 0x13F830 | 0x330 |
| `fn_1_13FB60` | 0x13FB60 | 0x258 |
| `fn_1_13FDB8` | 0x13FDB8 | 0x184 |
| `fn_1_13FF3C` | 0x13FF3C | 0x1BC |
| `fn_1_1400F8` | 0x1400F8 | 0x410 |
| `fn_1_140508` | 0x140508 | 0xDC |
| `fn_1_1405E4` | 0x1405E4 | 0x27C |
| `fn_1_140860` | 0x140860 | 0x68 |
| `fn_1_1408C8` | 0x1408C8 | 0x338 |
| `fn_1_140C00` | 0x140C00 | 0x43C |
| `fn_1_14103C` | 0x14103C | 0x138 |
| `fn_1_141174` | 0x141174 | 0x160 |
| `fn_1_1412D4` | 0x1412D4 | 0x180 |
| `fn_1_141454` | 0x141454 | 0xC8 |
| `fn_1_14151C` | 0x14151C | 0x10 |
| `fn_1_14152C` | 0x14152C | 0x2C |
| `fn_1_141558` | 0x141558 | 0x18C |
| `fn_1_1416E4` | 0x1416E4 | 0x13C |
| `fn_1_141820` | 0x141820 | 0xC8 |
| `fn_1_1418E8` | 0x1418E8 | 0x190 |
| `fn_1_141A78` | 0x141A78 | 0xDC4 |
| `fn_1_14283C` | 0x14283C | 0xF8 |
| `fn_1_142934` | 0x142934 | 0x74 |
| `fn_1_1429A8` | 0x1429A8 | 0x93C |
| `fn_1_1432E4` | 0x1432E4 | 0x34 |
| `fn_1_143318` | 0x143318 | 0x46C |
| `fn_1_143784` | 0x143784 | 0x80 |
| `fn_1_143804` | 0x143804 | 0x1DC |
| `fn_1_1439E0` | 0x1439E0 | 0x5C0 |
| `fn_1_143FA0` | 0x143FA0 | 0x4BC |
| `fn_1_14445C` | 0x14445C | 0xF8 |
| `fn_1_144554` | 0x144554 | 0x1DC |
| `fn_1_144730` | 0x144730 | 0x30 |
| `fn_1_144760` | 0x144760 | 0x188 |
