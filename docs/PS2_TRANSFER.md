# PS2 decomp transfer (T5, 2026-12-07)

Mechanical transfer of definitions and name candidates from the PS2 decomp
reference `YacaloX-Studios/cnk-decomp` into GCNE7D. This file is a review
surface only: nothing here has been written to `config/GCNE7D/symbols*.txt`.

## 1. Reference access

- Source: `https://github.com/YacaloX-Studios/cnk-decomp` (public, clone OK).
- Cloned to `/tmp/opencode/cnk-decomp`, `--depth 1`, commit
  `9a6c7f4` (2026-12-03).
- Useful trees:
  | path | content |
  |---|---|
  | `docs/01_FORMATS.md` | IGB v5 notes, VAGp, physics CSV |
  | `docs/05_GFC_SPEC.md` | ASSETS.GFC/GOB spec, verified on PS2 assets |
  | `docs/06_IGB_VARIANTS.md` | IGB slot variant, paged static data |
  | `docs/02_PHYSICS.md` | kart physics CSV layout |
  | `docs/08_SUBSYSTEMS.md` | the 67 hand-named PS2 functions by module |
  | `docs/10_TYPES.md` | how the machine-generated `include/engine/*.h` was made |
  | `tools/igb_lib.py` | byte-verified IGB parser (the best source of layouts) |
  | `tools/decomp_split.py` | `SYMBOLS` table: 67 name/module/description rows |
  | `src/decomp/real/*.c` | 440 decompiled bodies, 67 of them named |
  | `src/decomp/analysis/symbols.csv` | committed registry, 14,439 rows |
  | `include/engine/*.h` | machine-generated layout structs (`Unknown_a0_4_8`, ...) |

The clone also commits `SLUS_206.49` (the PS2 executable, 6.2 MB). It was
only read with `strings`/`grep` for evidence; it is **not** copied into this
repo and no bytes from it appear in the headers.

Important limitation found up front: **cnk-decomp has no Intrinsic Alchemy
class definitions.** There is no `igArenaMemoryPool`, `igMetaObject`,
`igSceneInfo`, `igIGBFile`, `igBlendEquationExt`, `igDecalExt`,
`igMultiTextureExt`, ... header. `src/decomp/analysis/symbols.csv` *is*
committed, but it is the address-first registry: of 14,439 rows, 13,916 are
`stub_code`, 226 `pseudo_stub`, 83 `stub_thunk`, 147 `real_logic` (no name)
and only 67 `real_c` (hand-named) - exactly the 67 names used below. Its type
headers are layout-derived anonymous structs with no engine identity. So the
transfer is built from the two things the repo *does* verify: the IGB/GFC
formats (with real record layouts) and the 67 hand-named functions.

## 2. Evidence collected for this transfer

All commands are cheap and reproducible; `orig/` is the retail image.

### 2.1 Meta-field type-name pool is shared

```sh
strings -a SLUS_206.49 | grep -E '^ig[A-Za-z0-9_]*MetaField$' | sort -u   # PS2
strings -a orig/GCNE7D/sys/main.dol orig/GCNE7D/sys/main.rel \
    | grep -E '^ig[A-Za-z0-9_]*MetaField$' | sort -u                     # GC
```

Result: 45 names in the PS2 binary, 50 in GCNE7D. **All 45 PS2 names are
present in GCNE7D**; GCNE7D adds `igMemoryDescriptorMetaField`,
`igShortArrayMetaField`, `igVec3fArrayMetaField`,
`igVertexBlendShaderCapsInfoMetaField`, `igVirtualCFuncMetaField`.
`igMetaField`, `igObjectRefMetaField`, `igVec3fMetaField` and `%s.gfc` are
literal strings in both binaries (`igMetaFieldList` is PS2-only). This is the strongest
single fact of the transfer: the IGB type/introspection naming is identical
across the two builds (as `docs/SYMBOLS.md` already found for the `E##` pool).

### 2.2 Same asset pipeline

- `orig/GCNE7D/files.txt` lists `assets.gfc` (0x3946C) and `assets.gob`
  (0x4820000).
- GCNE7D DOL strings: `%s.gfc`, `%s.gob`, `%s.igm`,
  `eventTrackerFileName = Velocity.igm`,
  `resourceTempMemoryPool.igm`.
- GCNE7D REL strings: `physics/kabase.csv`, `physics/kpbase.csv`,
  `physics/kpcrash.csv` (+ all other characters), `physics/surfparm.csv`,
  `physics/kartrepel.csv` — exactly the files described in
  `cnk-decomp:docs/02_PHYSICS.md`.
- GCNE7D REL strings: `Powerslide`, `RankingNode`, `RankingNodeList`,
  `RankingNodeMetaField`, `RankingSegment`, `LevelInfoRanking`,
  `kLeftSpline`, `kMaxSplines`, `kOptimalSpline`, `kRightSpline`,
  `MagGravSpline`, `igClut`, `igCompressedAnimationSequenceQS`,
  `igQuaternionfList`, `igViewportAttr`, `_iViewportX/Y/W/H`.
- PS2 binary contains the same script-event names (`spinout`, `burned`,
  `boost`, `jump`, `lifted`, `pushed`, `shocked`, `squashed`,
  `static`, ...) that GCNE7D exposes as `evt_*` handlers.

Both builds link Havok (PS2: 5 `Havok` strings, GC: 176), so collision code
exists on both sides.

## 3. Transferred definitions

New headers under `include/ig/`. Every definition carries an origin tag:
`[GC]` verified on GCNE7D, `[PS2]` PS2-side verification from cnk-decomp,
`[U]` unverified for GCNE7D.

| header | contents | status |
|---|---|---|
| `include/ig/ig_types.h` | `igU8..igS64`, `igF32/F64`, `igVec2f/3f/4f`, `igVec4uc`, `igMatrix44f` | names `[GC][PS2]`; element counts `[PS2]`; member names conventional `[U]` |
| `include/ig/ig_meta.h` | serialized `igMetaFieldDef` (12 B), `igMetaObjectDef` (24 B), `igMetaFieldEntry` (6 B); shared meta-field name pool; opaque `igMetaObject`/`igMetaField` | record layout `[PS2]` (byte-verified parser); runtime class layout **not** transferred `[U]` |
| `include/ig/ig_igb.h` | `igIGBHeader` (48 B), `igIGBSection`, `igIGBShaderSection`, ref/object records, magic/version/ref enums, stream order | `[PS2]` verified across 454 PS2 assets; GCNE7D has `igIGBFile::readFile` and the type-name pool `[GC]`; on-disc GC version/endianness `[U]` |
| `include/ig/ig_gfc.h` | `igGfcHeader` (24 B), `igGfcRecord` (12 B), `igStblFrameHeader` (5 B), zlib/raw flags, type-A record tag | `[PS2]` verified on PS2 assets; GCNE7D ships the same `assets.gfc`/`assets.gob` and `%s.gfc` strings `[GC]`; GC field values `[U]` |
| `include/ig/ig_arena.h` | `igArenaBlock` (12 B, bitfields `{pad4:4,size:20,f24:7,bit:1}` + u16 `{extra:12,eflag:4}`), `igArenaFlagByte` (`{f7:7,g1:1}`), debug magic `0x5556AAAF`, size macro, `igArenaPoolView` (+0x6C/+0x70) | `[GC]` verified: matches `tools/seeds/igArena_getMemorySize.c` and the codegen facts in `docs/TOOLCHAIN.md` round 3 |

Deliberately **not** defined, because no source has evidence:
`igSceneInfo`, `igIGBFile` class body, `igImageDirectory`, `igMetaObject`
runtime body, `igObjectRefMetaField` runtime body, `igArenaMemoryPool` full
class, the arena block-list type, `igMallocMemoryPool`, `igBlendEquationExt`,
`igDecalExt`, `igMultiTextureExt`, `igPointSpriteExt`, `igGraphics`,
`igAABox` (layout not proven; PS2's `aabb_corners_vu0` takes axes+centre, not
an AABB struct), `igColor`, `igQuaternionf`.

Sanity check (passes with no warnings):

```sh
gcc -std=c11 -Wall -Wextra -fsyntax-only -Iinclude \
    include/ig/ig_types.h include/ig/ig_meta.h include/ig/ig_igb.h \
    include/ig/ig_gfc.h include/ig/ig_arena.h
```

The headers do not include `dolphin/types.h` (its `s32` is `signed long`,
8 bytes on a 64-bit host) and keep their scalar typedefs local, so the
compile check is meaningful on the host as well as in a 32-bit target build.
A small probe (`sizeof`) prints the expected record sizes on both `-m32` and
`-m64`: `igIGBHeader` 48, `igMetaObjectDef` 24, `igMetaFieldEntry` 6,
`igGfcHeader` 24, `igGfcRecord` 12, `igStblFrameHeader` 5, `igArenaBlock` 12,
`igArenaFlagByte` 1.

## 4. Candidate symbol names

Source of every name: `cnk-decomp:tools/decomp_split.py` (`SYMBOLS` table)
and the matching `cnk-decomp:src/decomp/real/<name>.c` body. The PS2 addresses
are **not** transferable (different CPU/ABI/layout); these are name candidates
for GCNE7D functions that still have to be located and matched.

Confidence:
- **H** — shared functionality proven by identical strings/asset names in the
  GCNE7D image; the code path almost certainly exists, identity is the only
  open question.
- **M** — subsystem is present in GCNE7D (strings/classes) but the specific
  function family is inferred.
- **L** — generic engine/CRT pattern with no GCNE7D-specific anchor.

Proposed names keep the PS2 spelling (they are descriptive, not addresses)
unless noted; a few use `ig*`/`evt_*` prefixes for consistency with GCNE7D
conventions. These are proposals, not strings attested by the GC image.
GC module is a guess at DOL (engine/CRT) vs REL (game code).

### 4.1 Top-20

| # | cnk-decomp source | proposed GCNE7D name | GC module | why | conf |
|---|---|---|---|---|---|
| 1 | `sort_assign_rank` (`game/ranking`) | `ranking_sort_assign` | REL | GC has `RankingNode`, `RankingNodeMetaField`, `RankingNodeList`, `RankingSegment`, `LevelInfoRanking`; PS2 body is a rank assignment over entity records | H |
| 2 | `script_step` | `evt_script_step` | REL | 34-record `evt_*` handler table in GCNE7D REL; the PS2 binary carries the same event-name strings (`spinout`, `burned`, ...), so both builds run the same script VM | H |
| 3 | `script_step_b` | `evt_script_step_b` | REL | as #2 | H |
| 4 | `script_step_c` | `evt_script_step_c` | REL | as #2 | H |
| 5 | `script_step_d` | `evt_script_step_d` | REL | as #2 | H |
| 6 | `script_abort` | `evt_script_abort` | REL | clears the `0x1000` completion flag of the same VM | H |
| 7 | `tuning_scale` | `kart_tuning_scale` | REL | GC REL contains `physics/kabase.csv`, `physics/kpbase.csv`, `physics/surfparm.csv`, `physics/kartrepel.csv`, per-character `kpc*.csv` | H |
| 8 | `tuning_scale_b` | `kart_tuning_scale_b` | REL | as #7 | H |
| 9 | `tuning_scale_c` | `kart_tuning_scale_c` | REL | as #7 | H |
| 10 | `tuning_scale_d` | `kart_tuning_scale_d` | REL | as #7 | H |
| 11 | `kart_speed_ratio` | `kart_speed_ratio` | REL | physics CSVs + `Powerslide`/`kart:boost:*` strings in GC REL | H |
| 12 | `kart_state_check` | `kart_state_check` | REL | reads driver/AI-state block; GC REL has the kart boost/slide SFX and HUD states | M |
| 13 | `collision_support` | `collision_face_support` | REL | both builds embed Havok; track collision data exists in both | M |
| 14 | `layout_viewport` | `layout_viewport` | REL | GC has `igViewportAttr`, `_iViewportX/Y/W/H`, `m_pViewports`; both are 4-player split-screen games | H |
| 15 | `layout_viewport_b` | `layout_viewport_b` | REL | as #14 | H |
| 16 | `layout_viewport_c` | `layout_viewport_c` | REL | as #14 | H |
| 17 | `spline_accum` | `spline_accum` | REL | GC REL has `kLeftSpline`, `kRightSpline`, `kMaxSplines`, `kOptimalSpline`, `MagGravSpline` | H |
| 18 | `packed_bits_write` (`core/bitstream`) | `igBitStream_write` | DOL/REL | GC REL has `igCompressedAnimationSequenceQS`/`igCompressedTransformSequence1_5Data`; the format needs a bit packer | M |
| 19 | `packed_bits_read` | `igBitStream_read` | DOL/REL | as #18 | M |
| 20 | `varint_read` | `igVarInt_read` | DOL/REL | LEB128 reader used by the same container/stream code | M |

### 4.2 Secondary candidates

| source | proposed name | note | conf |
|---|---|---|---|
| `vec3_copy` (`math/vec`) | `vec3_copy` | 12-byte float3 copy; GC has `igVec3fMetaField`/`igQuaternionfList` | M |
| `lerp3` (`math/vec`) | `lerp3` | float3 lerp; same math family | M |
| `blit_palette_image` (`gfx/image`) | `igClut_remap` | GC has `igClut` + `igImageDirectory`; CLUT remap needed for CI textures | M |
| `pixel_format_convert` (`gfx/color`) | `igPixelFormat_convert` | GC uses GX texture formats; PS2 packing enum is PS2-specific | L |
| `type4cc_check` (`engine/objects`) | `igObject_typeIs` | 4cc tag compare; GC asset type names exist | L |
| `type4cc_check_b..e` | `igObject_typeIs_b..e` | four inlined twins | L |
| `bsearch16`, `bsearch16_b` | `bsearch16` | 16-byte record search; generic container | L |
| `bsearch12`, `bsearch12_b` | `bsearch12` | 12-byte record search | L |
| `index_of_int` | `index_of_int` | int-array index | L |
| `list_contains`, `list_contains_b` | `list_contains` | int-list membership | L |
| `interval_check`, `interval_check_b` | `interval_check` | 3-way range test | L |
| `defaults_init_entity` (`game/entity`) | `igEntity_defaultsInit` | sets 1.0f/100/101 fov defaults; GC game objects do the same | L |
| `object_init` | `igObject_init` | header/stride/identity init | L |
| `accessor_fields` | `igEntity_copyFields` | conditional field block copy (+0x60..+0x84) | L |
| `heap_alloc_block` (`core/mem`) | — | PS2 fixed-pool allocator; GCNE7D's arena uses `igArenaBlock` (different layout). **Do not** reuse this name/layout for the GC arena | L |
| `heap_stats` | — | 128-list heap walk; PS2-side heap only | L |
| `memcpy64` | — | 64-byte aligned copy; GCNE7D already links MSL `memcpy` in the DOL | L |
| `swap16`, `swap32` | — | byte swap; GCNE7D is big-endian and its MSL/OS layer already provides the swaps | L |
| `strcpy`, `strcat`, `strchr`, `strrev`, `itoa`, `format_scan`, `strtok_save_state` | — | MSL CRT; GCNE7D's DOL already contains the CodeWarrior runtime. Renaming game code after these would collide | L |
| `gaussjordan_solve`, `gaussjordan_solve_b` | `matrix_solve_gauss` | no GCNE7D anchor; the `gauss*` strings in both binaries come from qhull (`qh_gausselim`), not from this solver | L |
| `aabb_corners_vu0` | — | VU0 macro-mode; GCNE7D has no VU0 (see §5) | — |
| `matrix_invert_vu0`, `transform_point_vu0*`, `quat_lerp_vu0`, `quat_matrix_vu0`, `quat_invert` | `matrix_invert`, `transform_point`, `quat_lerp`, `quat_matrix`, `quat_invert` (concept only) | PS2 code is COP2/VU0; GCNE7D equivalents would be Gekko FP/paired-single and are **different functions** | — |
| `boot_iop_copy` | — | PS2 IOP boot; no GameCube analogue | — |

No race/item/weapon function is named in cnk-decomp: the 67 names cover
math, containers, strings, heap, script, kart tuning and ranking only. Item
and race code from the PS2 side has no names to transfer today.

## 5. What did not transfer, and why

| item | reason |
|---|---|
| `symbols.csv` (13,916/14,439 `stub_code`, 67 `real_c`) | committed but address-first; only the 67 `real_c` rows carry human names (the rest are `FUN_xxxxxxxx`), no signatures (already established in `docs/SYMBOLS.md`) |
| `include/engine/types.h`, `recovered_structs.h`, `substruct_seeds.h`, `signatures.h`, `logic_signatures.h` | machine-generated anonymous layouts (`Unknown_a0_4_8`, evidence scores). No engine identity, offsets belong to PS2 functions; importing them would invent structure for GCNE7D |
| `igArenaMemoryPool`, `igMallocMemoryPool`, `igMetaObject`, `igObjectRefMetaField`, `igSceneInfo`, `igIGBFile`, `igImageDirectory`, `igBlendEquationExt`, `igDecalExt`, `igMultiTextureExt`, `igPointSpriteExt`, `igGraphics` class bodies | not present anywhere in cnk-decomp (only some names in the PS2 binary); no layout evidence. Only the serialized IGB/GFC records and the GC-verified arena block header could be written |
| `igInterpretedShaderProcessor`, `igPsx2*` | PS2-only classes (already known from `docs/SYMBOLS.md`); GCNE7D has 39 `igGamecube*` classes instead |
| PS2 GS pipeline strings (the giant `.EXECUTE_*`/`.TRANS_*` shader table, `XGKICK`, `PSMT8`, `VU0` code) | PS2 graphics backend; GameCube uses GX/Flipper. Conceptually parallel, technically unrelated |
| PS2 VU0/COP2 math (`matrix_invert_vu0`, `transform_point_vu0*`, `aabb_corners_vu0`, `quat_*_vu0`) | no VU0 in Gekko; the *operations* exist but the functions and codegen do not transfer |
| `boot_iop_copy`, `docs/01_FORMATS.md` §8 IRX modules, VAGp audio (`ADPCM`), SFD video | PS2 platform I/O; GCNE7D uses its own DVD/DSP/THP paths |
| physics CSV **values** (`kp*.csv`, `surfparm.csv`) | data files, not code; the GC build ships `assets.gob`, and the parameter names are not decoded on either side |
| PS2 GFC `type-B` record layout | unresolved in cnk-decomp itself (`docs/05_GFC_SPEC.md` §6); only type-A is modelled |
| IGB "Info section" layout | `docs/01_FORMATS.md` gives a v5 layout that disagrees with the byte-verified parser; no reliable definition, so it was not written |
| PS2 heap layout (`heap_alloc_block`: min size +8, used +0x1c, freelist +0x20) | PS2-specific allocator; GCNE7D's arena block header is different and already GC-verified |
| PS2 executable bytes / any asset bytes | never copied; headers contain reconstructed definitions only |

## 6. Suggested next steps for the coordinator

1. Merge the candidate names selectively: `sort_assign_rank` and the
   `script_step*` family first (highest evidence, and the REL already has the
   `evt_*` table to anchor them).
2. Locate the physics tuner by xref to the `physics/kabase.csv` etc. strings
   in the REL; `string-xref` alone won't name the accessor, but the table
   offsets PS2 found (`+0x24/+0x28`, `+0x268`, `+0x170/+0x174`) are useful
   structural hints when matching the GC function.
3. If an IGB asset from GCNE7D is ever extracted, parse it with
   `cnk-decomp:tools/igb_lib.py` to confirm the GC endianness/version before
   promoting `include/ig/ig_igb.h` from `[PS2]` to `[GC]`.
4. The arena header (`include/ig/ig_arena.h`) can be used now for the
   remaining pool methods (`trimArenaBlock`, `free`, `realloc`,
   `memoryOperation`, `dump`) that `docs/SYMBOLS.md` lists as unreferenced —
   the header does not depend on their assert strings.
