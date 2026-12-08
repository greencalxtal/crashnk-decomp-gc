# Toolchain

## Versiones instaladas

| Herramienta | Versión | Ruta |
|---|---|---|
| dtk | 1.9.1 | `build/tools/dtk` |
| binutils GC/Wii | 2.42 | `build/tools/binutils` |
| CodeWarrior GC | `compilers_20251118` | `build/compilers/GC/{1.0…3.0a5.2}` |
| wibo | 1.0.0 | `build/tools/wibo` |
| objdiff-cli | 3.5.1 | `build/tools/objdiff-cli` |

Instalación: `scripts/fetch_tools.sh`. El enlazador del DOL es `mwld GC/1.3.2`
(el REL usa `GC/2.7` por el límite de objetos; ver `docs/PIPELINE.md`).

## Identificación del compilador (F2)

Método: compilar una función semilla en C, extraer su `.init` y comparar
palabra a palabra con los bytes retail del DOL.

Semilla: `tools/seeds/runtime_mem.c` = `memset`, `__fill_mem` y `memcpy` de MSL
(fuente de ogws/mkw, `lib/runtime/__mem.c`), 0x138 bytes en `.init:0x80003100`.
Script: `scripts/mwcc_sweep.py`.

```sh
python3 scripts/mwcc_sweep.py --source tools/seeds/runtime_mem.c \
    --section .init --offset 0 --size 0x138
```

Resultado (palabras idénticas de 78; la única diferencia restante es el
desplazamiento de `bl __fill_mem`, que el enlazador resuelve y el objeto deja
como placeholder):

| Familia | Versiones | Score |
|---|---|---|
| CW 1.0–1.2.5n | 1.0, 1.1, 1.1p1, 1.2.5, 1.2.5n | 4–5/78 |
| CW 1.3 | 1.3 | 48/78 |
| CW 1.3.2–2.7 | 1.3.2, 1.3.2r, 2.0, 2.0p1, 2.5, 2.6, 2.7 | **77/78** |
| CW 3.0a3–3.0a5.2 | 3.0a3, 3.0a3.2, 3.0a3.3, 3.0a3.4, 3.0a3p1, 3.0a5, 3.0a5.2 | 13/78 |

Conclusiones:

- **3.0a\* queda descartado** y ≤1.3 también.
- 1.3.2–2.7 generan código idéntico para el runtime MSL; esta semilla no los
  discrimina. Candidata por defecto: **GC/1.3.2**, coherente con el `mwld
  GC/1.3.2` que reproduce el DOL byte a byte.
- Siguiente paso para discriminar dentro de la familia: una función del engine
  (`igArena*`, matemáticas, switch/FP) con C conocido.

## Flags

Base validada con las semillas (GC, no Wii):

```
-O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
-fp_contract on -str reuse -enum int -proc gekko
-nodefaults -align powerpc
-DNDEBUG=1
```

Notas:

- `-multibyte` **no existe** en los compiladores de GC (error "Unknown
  option"); es de Wii (`-enc SJIS` en su lugar).
- Runtime/libc: `-use_lmw_stmw on -str reuse,pool,readonly -gccinc -common off`.
- Objetos del REL: añadir `-sdata 0 -sdata2 0`.
- `-O4,p` + `-inline auto` reproducen el runtime MSL; no se ha probado todavía
  la variante de optimización en código de juego.

## Ronda 3 (2026-12-07): semilla engine `igArenaMemoryPool::getMemorySize`

Semilla: `tools/seeds/igArena_getMemorySize.c` (DOL `.text:0x8001B128`, 0x158 B,
la más pequeña de las `igArena*` ya nombradas por string).

```sh
python3 scripts/mwcc_sweep.py --source tools/seeds/igArena_getMemorySize.c \
    --section .text --offset 0x157A8 --size 0x158
```

Resultado: **26/86 words (185/344 bytes) idéntico en 1.3.2–2.7**; 3.0a\* cae a
3–6/86 (descartado de nuevo). Los grupos A–D no se discriminan con esta
función: la versión exacta sigue abierta, candidata GC/1.3.2 (runtime MSL
77/78 + `mwld GC/1.3.2` byte-exacto en el DOL).

Lo que la reconstrucción ya reproduce byte a byte (patrones extraídos con
sondas en `/tmp/opencode/probe_*.c`):

- Cabecera de bloque Alchemy: bitfields u32 `{pad4:4, size:20, f24:7, bit:1}`
  (`size` = `rlwinm r,r,24,12,31`; `bit` = test con `lbz r0,3(rX); clrlwi.`),
  halfword u16 `{extra:12, eflag:4}` en +8, tamaño reconstruido como
  `size + (extra << 20)` (la lectura `<<20` se fusiona en un solo
  `rlwinm r,r,16,0,11`).
- Test del byte `p[-1]`: bitfield u8 `{f7:7, g1:1}` comparado `== 1` →
  `clrlwi r0,r0,31; cmplwi r0,1; bne` (ni `& 1` con record ni `== 1` sobre
  el byte pelado).
- El test del bit de bloque debe escribirse `if (blk->bit == 0)` — cwcc
  **canoniza** `!(x & 1)` y `x & 1` al mismo código; `== 0` produce el layout
  retail (brazo de dos campos fuera de línea con `bne`).
- La reasignación del puntero debe hacerse sobre el **parámetro** in situ
  (`ptr = (char*)ptr - sz`) para que el `subf` escriba el registro hogar de
  la variable (`subf r31,r4,r31`), no un registro fresco.

Deltas restantes (empates de asignación de registros, no reproducidos):
`sz` cae en r4 (retail) vs r3 (nuestro), `blk` en r3 (retail) vs r5, y el
prólogo retail planifica `lwz r0,0x70(r3)` antes del `stw r31`/`mr r31,r4`.
Probar: funciones FP/switch del engine (donde B/C/D difieren) o completar el
empate de registros de esta semilla.

## Ronda 2 (2026-12-07): máscara de relocaciones y grupos de codegen

`scripts/mwcc_sweep.py` ahora soporta cualquier sección del DOL y enmascara los
campos con relocación del objeto (`SDA21`/`ADDR16`/`HA`/`LO` → `0xFFFF0000`,
`REL24` → `0xFC000003`), porque a nivel de objeto no pueden coincidir con el
encoding retail.

Segunda semilla: `tools/seeds/runtime_global_chain.c` (`__destroy_global_chain`
+ `__register_global_object`, `.text:0x80006AE0..0x80006B40`):

```sh
python3 scripts/mwcc_sweep.py --source tools/seeds/runtime_global_chain.c \
    --section .text --offset 0x1160 --size 0x60
```

1.3.2–2.7 empatan de nuevo a 20/24 palabras (las 4 restantes son
planificación de instrucciones y offsets `sda21`).

Discriminador sintético (`tools/seeds/discriminate.c`, switch denso/disperso,
FP, división, rotación, copia de struct): la familia se separa en **cuatro
grupos de codegen**:

| Grupo | Versiones |
|---|---|
| A | 1.3, 1.3.2, 1.3.2r |
| B | 2.0 |
| C | 2.5, 2.6 |
| D | 2.7 |

(2.0p1 difiere sólo en FP). `GCCI Ver.1.09` del DOL es la versión de la librería
GameCube CI, no del compilador; no identifica `mwcc`.

**Candidata por defecto: GC/1.3.2.** Se fijará la versión exacta cuando una
función del engine con C fiel matchée sólo con uno de los grupos.

## Ronda 4 (2026-12-07): engine seed `fn_8008AB80` — 1.3.2 REFUTED, family is ≥ 2.0

Seed: `tools/seeds/fn_8008AB80_init.c` (DOL `.text:0x8008AB80`, 0x40 B — small
"fill arg struct + call" helper from the engine region, reconstructed from
retail asm). Retail shape: `stwu/mflr` prologue interleaved with a pipelined
16-byte member copy (two FP regs in flight, `lfs f1/f0` alternating with
`stfs` into `dst->0xC..0x18`), then `bl fn_8008AB38`.

```sh
python3 scripts/mwcc_sweep.py --source tools/seeds/fn_8008AB80_init.c \
    --section .text --offset 0x85200 --size 0x40
```

Scores (16 words; the only non-matching word is the masked `bl` target):

| Compiler group | Versions | Score | bytes |
|---|---|---|---|
| ≤ 1.2.5 | 1.0, 1.1, 1.1p1, 1.2.5, 1.2.5n | 3/16 | 18 |
| 1.3.x | 1.3, 1.3.2, 1.3.2r | 8/16 | 36 |
| **2.0–2.7** | 2.0, 2.0p1, 2.5, 2.6, 2.7 | **16/16** | **60/64** |
| 3.0a* | 3.0a3…3.0a5.2 | 0/16 | 12 |

**Verdict: the engine object code in the DOL was generated by mwcc ≥ 2.0.**
The round-2/3 default candidate GC/1.3.2 is refuted for engine code (it
serializes the copy into one FP register instead of pipelining two in
flight). The exact version inside 2.0–2.7 is still open: all of 2.0, 2.0p1,
2.5, 2.6, 2.7 emit identical bytes for this seed, and the round-2/3 seeds
(`runtime_mem.c`, `runtime_global_chain.c`, `igArena_getMemorySize.c`) tie
across the whole family as before.

Key codegen findings:

- The pipelining is triggered by **`const` on the source pointer**: with
  `const struct Src*` every 2.x compiler hoists the next `lfs` above the
  previous `stfs` (two FP loads in flight, `f1`/`f0` alternating); 1.3.x
  never pipelines this shape, `const` or not. Without `const` all of
  1.3.2–2.7 serialize identically (8/16) — the qualifier changes the
  may-alias picture for mwcc's scheduler.
- Opt level locked on this seed: only `-O4,p` gives 16/16;
  `-O3`/`-O2`/`-O1` give 8/16, `-O0` gives 2/16. Round-2/3 base flags stand.
- The `fn_800A9F60`-style seed written first (`sph_test`, dot product +
  `d <= b->w` with `cror eq,lt,eq` bool return) reaches the masking ceiling
  21/23 for the whole 1.0–2.7 family (HA/LO reloc words masked): useful as a
  flags/shape probe, not a version discriminator (no frame → no scheduling
  differences). Retail needs `-sdata 0 -sdata2 0` for globals accessed via
  `lis + lfs @l` (otherwise the float global lands in .sdata/.sdata2 and the
  object is 4 bytes short, breaking word alignment for the whole sweep).
- Matrix-style seeds (`tools/seeds/fn_800D23C4_mat.c`, DOL
  `.text:0x800D23C4`): retail keeps partial sums in **dead stack homes**
  (8/12/16(r1), never reloaded) and emits separate `fmuls`/`fadds` with no
  `fmadds` at all, unlike the `fn_800A9F60` dot product which uses `fmadds`.
  Both quirks reproduce together only with an **address-taken local struct**
  (`Vec3 t; Vec3* tp = &t; tp->x = …`) **plus `-fp_contract off`**; with
  `-fp_contract on` everything fuses into `fmadds`. That implies either
  per-file `-fp_contract` settings inside the engine or another source
  shape. The reconstruction still ties at 3/40 for 1.3.2–2.7 (register
  allocation/scheduling of the two `out2` partials differs) — not a
  discriminator in its current state.

Consequences for the build config (for the coordinator to verify):

- Engine C units must compile with a 2.x compiler, not GC/1.3.2. Working
  hypothesis **GC/2.7** (same version as the REL `mwld`, single toolchain for
  game code), pending a seed that splits 2.0–2.7.
- `mwld GC/1.3.2` for the DOL stays valid — it is a *linker* fact
  (byte-exact DOL), independent of the compiler version of the engine
  objects.
- `src/runtime/__mem.c` (MSL memset family) matched the whole family at
  77/78 before, so switching its compiler to 2.x should not regress it;
  verify with `ninja` after switching `configure.py`.

### Ronda 5 addendum: `.comment` metadata discriminator

The dtk-template `.comment` docs (comment_section.md) plus an empirical
probe (each compiler, trivial seed, `build/f2/scratch/`) map the `.comment`
version byte: CW GC 1.3.2 → 10, 2.0/2.5/2.6 → 10 (compiler field `2.4.7`),
**2.7 → 11**, 3.0a5.2 → 15 (compiler field `4.0.0`). The "one version byte"
that separates 2.5/2.6 from 2.7 objects is exactly this metadata field —
there is no code difference, and retail DOL/REL contain no `.comment`
section, so the exact member is unknowable from the artifacts. The
{2.5, 2.6, 2.7} code tie stands; `configure.py` uses GC/2.7 as the
representative.

## Ronda 5 (2026-12-07): engine compiler narrowed to {2.5, 2.6, 2.7}

### Result

New seed **`tools/seeds/fn_800A70F4_mscale.c`** (DOL `.text:0x800A70F4`,
0xA0 B — in-place scale of a 4x3 matrix by a Vec3 passed by value):

```sh
python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800A70F4_mscale.c \
    --section .text --offset 0xA1774 --size 0xA0 \
    --flags "-O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off \
             -fp_contract on -str reuse -enum int -proc gekko -nodefaults \
             -align powerpc -sdata 0 -sdata2 0 -c"
```

Scores (40 words; 160/160 bytes for the winning group):

| Versions | Score | bytes | size |
|---|---|---|---|
| 1.0–2.0p1 (incl. 1.3.2) | 1/40 | 66 | 0xc4 |
| **2.5, 2.6, 2.7** | **40/40** | **160/160** | **0xa0** |
| 3.0a3–3.0a5.2 | 0/40 | 48 | 0xb0 |

**Verdict: the engine code in the DOL was generated by mwcc 2.5, 2.6 or
2.7.** 2.0, 2.0p1, 1.3.x and 3.0a* are all refuted on retail bytes. This is
the first clean single-group match of the whole effort.

Second seed **`tools/seeds/fn_800B3AE8_hoist.c`** (DOL `.text:0x800B3AE8`,
0x98 B — u32 colour → 4 floats via the 0x4330/2^52 idiom) independently
excludes **2.0p1**: 38/38 (byte-perfect) for 2.0/2.5/2.6/2.7 but only
16/38 (size 0xa4) for 2.0p1 — its FP register allocation re-loads the 2^52
double before every conversion and grows the frame. 2.0p1 was the last
untested member of the family; round 4's fn_8008AB80 could not split it.

**2.5 vs 2.6 vs 2.7: no code difference found.** All three emit
byte-identical `.text` for every source tested this round (7 synthetic
corpora + `discriminate.c` + flag variants at `-O3/-O2/-fp_contract
off/-opt speed`). The round-2 "group D = 2.7" claim does not reproduce in
code — the only byte that differs between 2.5/2.6 and 2.7 objects is one
version byte in the `.comment` section (metadata, not code). Treat
{2.5, 2.6, 2.7} as one codegen group; the exact member is unknowable from
object code alone.

### How the split works (codegen insight)

`fn_800A70F4(float* m, V3 s)` scales a 4x3 matrix in place, 12 serialized
`lfs/fmuls/stfs` triples. The multiply-by-value argument is the trigger:

- **mwcc 2.0** re-loads the scale component (`lfs f0, 0(r4)`) for *every*
  element and allocates a fresh register pair per element (object grows to
  0xc4);
- **mwcc 2.5+** hoists all three scale loads up front into f3/f2/f1 and
  reuses them across the 12 elements (0xa0 = retail exactly).

More generally, this round established that **every** codegen difference
between 2.0 and 2.5+ found so far (synthetic `s8_add`, `s16_mix`,
`v3_scale`, `s16_from_v3`, plus this seed) involves a **by-value struct
argument** (hidden-pointer ABI): 2.0 serializes load/mul/store per element
and keeps `stwu`/LR-save ahead of member loads; 2.5+ pipelines two loads in
flight, hoists leading member loads above `stwu`/LR-save, and keeps the
by-value copy across calls. Pointer-argument versions of the same shapes
compile identically in 2.0 and 2.7 (verified), so the by-value ownership
is what unlocks the 2.5+ scheduler.

### Sweep tooling fix

`scripts/mwcc_sweep.py`: relocation masks are now applied to the whole
containing instruction word (`offset & ~3`). Previously `ADDR16_HA/LO`
relocs (which live at byte offsets word+2, e.g. `lis @ha`) were keyed by
their raw offset, never matched a word boundary, and went unmasked —
costing 2–4 false mismatches per function that references globals via
`lis/addi` or `lis/lfs` pairs. Scores for seeds using those idioms change
accordingly (e.g. fn_801A60C0: 19/25 → 20/25; fn_800B3AE8 needs no
unmasked words now).

### Other seeds and findings (partials, kept for F4)

- **`tools/seeds/fn_801A60C0_stackfwd.c`** (renamed from
  `fn_801A60C0_byval.c`; DOL `.text:0x801A60C0`, 0x64 B): pure
  stack-argument forwarding wrapper (8 reg args + `{void*, short, short}`
  stack args, branch on `.bss` word `lbl_80261720`, forwards to
  `fn_801A6124`/`fn_801A6384`). 20/25 in 1.3–2.7 (ties); the 5 remaining
  words are a pre-branch scheduling tie. Documented ABI facts from probes
  (`build/f2/abi_probe2.c`): every stack scalar is stored sign-extended as
  a full word in its 4-byte slot and a `short` stack arg is read back with
  `lha` at slot+2; a by-value struct NEVER occupies the parameter slots in
  place — it is passed as a hidden pointer to a caller-made copy (this
  refuted the round-4 lead's "12-byte struct by value on the stack"
  reading of this function).
- **`tools/seeds/fn_800A9EF0_cmp.c`** (DOL `.text:0x800A9EF0`, 0x70 B):
  path/volume validity check (`b->f8 > b->f14` early-out, inlined helper
  calls, `ret == 2` via `subfic/cntlzw/srwi`). 21/27 in 2.0–2.7 (ties,
  wrong prologue order: retail schedules the two `lfs` member loads between
  `mflr` and the LR save, our compile puts both saves first). Faithful C
  reconstructed and documented for F4; not a discriminator because the
  params are plain pointers (see by-value rule above).
- **`tools/seeds/fn_800D23C4_mat.c`** (round-4 matrix seed): signature
  fixed this round — retail stores `o2` through r6, so there is an unused
  4th GPR arg (`void* X`) between `o1` and `o2`; size now matches (0xa0).
  Body still ties at 3/40 across 1.3–2.7: retail's FP allocation multiplies
  in place into the load register, keeps partial1 in f9 and defers the t.z
  dead store until after the o2 block. No source variant tried (plain
  local, address-taken `tp`, mul-first operand order, `const` m, by-value
  helper call/return) reproduces it. The dead-stack-home + no-fmadds idiom
  itself remains reproducible with address-taken local + `-fp_contract
  off` (per-file flag).

### Consequences for the build config (for the coordinator to verify)

- **Engine C units: compile with `GC/2.7`** (byte-identical to 2.5/2.6 on
  all tested code; same version as the REL `mwld`, so one toolchain for
  game code). 2.5 or 2.6 would be equally valid; 2.7 is the pragmatic
  pick.
- Round-4's working hypothesis (2.x) is now precise: {2.5–2.7}, NOT 2.0,
  NOT 2.0p1.
- `mwld GC/1.3.2` for the DOL stays valid — a *linker* fact, independent
  of the compiler version.
- `-sdata 0 -sdata2 0` confirmed needed for engine units referencing
  `.rodata`/`.sdata2` constants (`fn_800B3AE8` accesses its constants
  through `lis+addi+lfd` and `lis+lfs` pairs).
- Base flags stand (`-O4,p -inline auto -fp hardware -fp_contract on -str
  reuse -enum int -proc gekko -nodefaults -align powerpc`); the matrix
  family (`fn_800D23C4` et al.) additionally needs `-fp_contract off`,
  implying per-file flag variation inside the engine.

## Round 6 (2026-12-08): first engine unit, flags confirmed

`src/ig/igArenaMemoryPool.cpp` matches all 86 words of `getMemorySize` and
links byte-exactly with `GC/2.7` and `cflags_engine` (`-O4,p -inline auto`,
`-sdata 0 -sdata2 0`). Engine `.text` 0x800094EC..0x800740C0 never uses r13.

It supersedes the round-3 seed, which had two wrong constants (the head
sentinel is `0xAAAAAAAF`) and blamed the remaining words on register
allocation. What closed it:

- the block-size logic is an inline helper used by both paths;
- the long-header test reads the block header's `bit` (`block->bit == 1`),
  which keeps `addi r3,r31,-4` ahead of the `lbz`;
- the method is `const`: the member load then moves above the r31 save;
- the report function is variadic (`crclr 4*cr1+eq`).
