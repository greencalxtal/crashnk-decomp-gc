# REL subsystem map

Where each part of `main.rel` .text lives, for assigning work. Units come from
`tools/carve_rel.py` (cuts at the per-TU static initializers); this map groups
them by evidence: strings, meta-object names and RTTI their functions use.

A boundary between two rows is a unit boundary, but the unit where the topic
changes is a judgement: confidence says how far to trust the name and extent.
Correct a row when a worker learns more. "VV" is the prefix (`vv*`) of the
classes layered on Alchemy (`ig*`).

| .text | KB | Units | Functions | Subsystem | Confidence | Evidence |
|---|---|---|---|---|---|---|
| `000000`-`014B30` | 83 | 17 | 382 | Boot, shell, track loading, ghosts | medium | `initIGMemPools`, `Track`/`Kart`/`Char` pools, `gfx/tracks/%s.igb`, `ghost/ghost%d-*.gst` |
| `014B30`-`020CBC` | 48 | 13 | 172 | Camera | low | only `camera/chasecam.csv` in the first unit |
| `020CBC`-`027E34` | 28 | 4 | 207 | Input and controls | low | `DEVICE_TYPE_STANDARD`, `LEFT_STICK_*`, `WHEEL_*` in the first unit; the rest has no strings |
| `027E34`-`038434` | 66 | 19 | 225 | Unidentified | low | sound event names (`item:wumpa:pickup`), `%s-anim-cam` |
| `038434`-`058268` | 128 | 25 | 535 | Front end: menu logic, saves, network setup | medium | `ui/%s/desc.dat`, `adv_save`, `sgname_global`, `net_cfg_jmp`, `ghost/ghosttimes.csv` |
| `058268`-`066920` | 58 | 4 | 119 | Unidentified race code | low | `hud:lap++`, `sfx/ash` |
| `066920`-`06C80C` | 24 | 9 | 100 | AI tables and unidentified | low | `common/dda/%s_rubberbanding.csv`, `..._pathselection.csv` |
| `06C80C`-`075864` | 36 | 17 | 106 | Actor classes | medium | one 6-function unit per class name: `warppad`, `mask`, `crate`, `player`, `kart`, `twister`, `shield` |
| `075864`-`07CF80` | 30 | 13 | 148 | AI difficulty | high | `dda/difficulty.csv`, `dda/aiweaponusage.csv` and 9 more |
| `07CF80`-`08AC70` | 55 | 17 | 310 | Game progression and unlocks | high | `gameprogression/*.csv` |
| `08AC70`-`0A12B4` | 90 | 15 | 226 | Kart physics | medium | `physics/surfparm.csv`, `physics/kartrepel.csv`, `PlayerKart`; vtables of Havok classes |
| `0A12B4`-`0AC6B0` | 45 | 45 | 300 | Obstacles, hazards, track events, animation | medium | `obstacles/%s_actions.csv`, `hazard:*`, `animations/%s_anims.csv`; most adopted units |
| `0AC6B0`-`0B8F44` | 50 | 16 | 144 | Game modes and scene dispatch | low | `_dispatcher`, `game_mode_adventure`, `race_adv_*`, `overlays2` |
| `0B8F44`-`0E3794` | 170 | 93 | 753 | Weapons, items, power-ups | high | `weapons/rocket`, `items/wumpa`, `powerups/crate_*`, `weapon:explosion:*` |
| `0E3794`-`102288` | 123 | 26 | 410 | HUD | medium | `gfx/hud/positionnumbers/%i.igb`, `HUD_%s`, `RelicTime`, `hud:*` |
| `102288`-`1095B0` | 29 | 7 | 108 | Game audio | medium | `audio/voices.csv`, `audio/music.csv`, `.dsp` |
| `1095B0`-`1159D4` | 49 | 9 | 123 | HUD: speedometer, minimap, loading | medium | `Speedometer`, `hud/dotcolors.csv`, `loading` |
| `1159D4`-`13545C` | 127 | 2 | 241 | Post-race screens and leaderboards | medium | `hud/postrace_base.csv`, `leaderboard%dchar` |
| `13545C`-`136404` | 4 | 4 | 27 | REL runtime and GBA link | high | `gcn_relocatable.c`, `__destroy_global_chain`, `gba_upload_*` |
| `136404`-`178AA4` | 266 | 14 | 1229 | VV core: errors, file systems, zlib, memory card | medium | `vverrordriverdefaultgcn.cpp`, `vvFsDeviceGob`, `inflate 1.1.3`, `gcnmc` |
| `178AA4`-`1985F0` | 127 | 3 | 799 | Level data and scene object classes | high | meta names `vvSplineObj`, `vvInstancedNode`, `LevelInfo*` |
| `1985F0`-`1D4AEC` | 241 | 24 | 1024 | GUI (`MyMenu*`), front-end screens, cut-scenes | high | meta names `MyMenu*`, `ui/charselect.csv`, `ui/trackselect.csv`, `playCutscene` |
| `1D4AEC`-`2322C0` | 374 | 33 | 1860 | VV rendering, effects and sound classes | high | meta names `PVS*`, `vvParticle*`, `vvLight*`, `vvCorona`, `igVoiceGroup` |
| `2322C0`-`237090` | 19 | 5 | 100 | Unidentified | low | no strings; the physics parsers call into it |
| `237090`-`23C908` | 22 | 4 | 151 | Havok: serialisation | medium | `DefaultStreambufSource`, `RigidBodyCollection` |
| `23C908`-`24001C` | 14 | 6 | 118 | VV memory pool wrappers and video playback | medium | `vvIgArenaMemoryPoolExceptionWrapper`, `video/%s/%s`, `.sfd` |
| `24001C`-`2BB048` | 492 | 160 | 1743 | Havok physics | high | RTTI `Havok::*` and `hk_*`, parser keywords (`BEGIN_CONSTRAINT`, `RIGIDBODY`) |
| `2BB048`-`2EDC64` | 203 | 1 | 289 | qhull | high | `qhull Qt Pp W1e-7 E1e-7`, `qh_*` messages; its global state is used up to 0x2ED308 |
| `2EDC64`-`2F3170` | 21 | 8 | 47 | Unidentified | low | no strings; calls into the Havok range |

## Middleware in the REL

| Library | Size | Source | Consequence |
|---|---|---|---|
| Havok (rows "Havok") | about 515 KB | proprietary, none public | decompile or replace; the largest single block |
| qhull | about 205 KB | public (qhull.org) | source transfer; version not identified yet |
| zlib 1.1.3 inflate | small, in "VV core" | public | source transfer |

Havok also reaches into game code: kart physics emits virtuals of Havok
classes from its headers.

## Units over 30 KB

These have no initializer inside to cut at, so they likely hold several
original TUs: `tu_2bb048` (203 KB), `tu_13b304` (186 KB), `tu_1159d4` (114 KB), `tu_26893c` (73 KB), `tu_1870c4` (69 KB), `tu_178aa4` (57 KB), `tu_1a1d54` (54 KB), `tu_08ac70` (53 KB), `tu_2147e4` (48 KB), `tu_1bb4c4` (39 KB), `tu_058268` (36 KB), `tu_1985f0` (31 KB), `tu_1ef49c` (30 KB), `tu_22aaac` (30 KB).

## Working on a unit

```sh
python3 tools/draft_unit.py tu_08ac70      # drafts
python3 tools/carve_rel.py --unit tu_08ac70  # the data it uses
```

To adopt a range, add its entry to `config/GCNE7D/splits_rel.txt` and run
`python3 tools/carve_rel.py`: the auto units are rebuilt around it.
