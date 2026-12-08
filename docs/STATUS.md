# Estado del proyecto

Actualizado: 2026-12-07 (lote F0/F1).

## Hashes verificados

| Fichero | sha1 | Estado |
|---|---|---|
| `orig/GCNE7D/sys/main.dol` | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` | retail |
| `orig/GCNE7D/sys/main.rel` | `4a1c8e528035f18103d27bf77ce25026c8748e25` | retail |
| `build/GCNE7D/main.dol` | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` | **match** |
| `build/GCNE7D/main_rel/main_rel.rel` | `4a1c8e528035f18103d27bf77ce25026c8748e25` | **match** |

## Toolchain instalado (`build/`, gitignored)

| Herramienta | Versión |
|---|---|
| dtk | 1.9.1 (`3eb7314`) |
| gc-wii-binutils | 2.42 |
| CodeWarrior GC | `compilers_20251118` (`build/compilers/GC/*`) |
| wibo | 1.0.0 |
| objdiff-cli | 3.5.1 |

Instalación reproducible: `scripts/fetch_tools.sh` (usa `tools/download_tool.py`).

## Pipeline

- `scripts/extract_iso.py`: parser stdlib del FST del ISO NKit; escribe
  `orig/GCNE7D/sys/main.dol`, `main.rel` y `files.txt` (6.357 entradas), valida sha1.
- `dtk dol config` + `dtk dol split`: 22.049 funciones, 1.285 objetos
  (78 DOL + 1.207 REL). Splits al 100 % de los bytes, sin solapes.
- `python3 configure.py` + `ninja`: genera `build.ninja`, `objdiff.json`,
  `compile_commands.json`, `build/GCNE7D/report.json` y `build/GCNE7D/ok`.

## Estado de toolchain REL/símbolos

- `symbols_rel.txt` es gestionado por dtk (write-back completo en cada
  `dtk dol split`); `tools/filter_rel_symbols.py` lo reduce a `.text`/`.bss`
  tras cada split porque dtk 1.9.1 no puede cargar entradas REL de secciones
  que aún no tienen nombre (`.ctors/.dtors/.rodata/.data` se nombran durante
  el análisis, después de aplicar símbolos). Si aparecen entradas duplicadas
  por dirección, `tools/dedupe_rel_symbols.py` las resuelve a favor del nombre
  de usuario.

## Hallazgos del baseline (F1)

1. **mwld 1.3.2 no puede enlazar el REL**: a partir de ~1170 objetos falla con
   `'<obj>.o' is not a valid library file` (probado con rsp y argumentos
   directos; no es límite de rsp ni de ficheros abiertos). mwld 2.7 y 3.0a5 sí.
   Solución: `linker_version_by_module = {1: "GC/2.7"}` en `configure.py`
   (el DOL sigue usando 1.3.2, con el que matchea).
2. **Índices de sección del REL**: el REL retail tiene `.text` en la sección 3
   (`.ctors` 4 … `.bss` 8) mientras que el ELF de mwld las ponía en 1…6.
   dtk 1.9.1 no remapea índices (`match_section_index` es un TODO), lo que
   rompía cabecera, tabla de secciones, bits exec y tabla de relocaciones.
   Solución: `asm/pad_sections.s` + `config/GCNE7D/module_ldscript.tpl` añaden
   dos secciones no permitidas antes de `.text`; dtk las escribe como entradas
   vacías y los índices coinciden.
3. **2 relocaciones HA/LO perdidas**: el REL retail las tiene en
   `.text:0x135D2A`/`0x135D32` con destino sección 2 + addend `0x24F0`, pero la
   tabla de secciones de esa sección está vacía (artefacto del build retail).
   `add_relocations` en `config.yml` las recrea apuntando al símbolo
   `dtk_pad2` (definido en la sección pad 2) con addend `0x24F0`.

Con esto el REL coincide byte a byte: cabecera, tabla de secciones, tabla de
imports y 79.853 registros de relocación.

## Compilador (F2, estado 2026-12-07)

- **Familia cerrada a {2.5, 2.6, 2.7}** (ronda 5, `fn_800A70F4_mscale`: 40/40
  words byte-perfect solo para ese grupo, 160/160 B; ronda 4 `fn_8008AB80`
  ≥2.0 refutó 1.3.x; `fn_800B3AE8_hoist` excluye 2.0p1). Los tres compiladores
  son byte-idénticos en código (solo difiere un byte de `.comment`).
- Representante en `configure.py`: **`mw_version GC/2.7`** (coincide con el
  `mwld GC/2.7` del REL, un solo toolchain). Verificado: `__mem.c` sin
  regresión (3 funciones matcheadas, 1/1286 unidades), `ninja` verde con
  ambos hashes retail.
- Flags fijados: `-O4,p -inline auto` (único nivel al 16/16 en ronda 4);
  objetos engine `-sdata 0 -sdata2 0`; ABI: structs por valor nunca ocupan
  los slots de parámetros (puntero oculto a copia del caller).
- El `mwld GC/1.3.2` del DOL sigue siendo válido (hecho del *enlazador*).

## Transferencia PS2 (T5)

- `include/ig/` (5 headers: `ig_types`, `ig_meta`, `ig_igb`, `ig_gfc`,
  `ig_arena`) transferidos de `cnk-decomp` (PS2). Layout del bloque arena
  `[GC]`-verificado; IGB/GFC `[PS2]`-verificados contra 454 assets; sin
  definiciones de clases del engine (no existen en la referencia).
- Tabla de candidatos en `docs/PS2_TRANSFER.md`; fusión en `symbols.txt`
  pendiente tras la ronda F3 de symbolization.

## Símbolos (F3, 2026-12-07)
- F3 sweep 2 en `main` (`3e40123`): **401 renames DOL** — 356
  `<Class>_getMetaObject` (string de clase + `bl fn_80057240`, 0x124 B),
  24 libpng 1.2.x, 4 zlib 1.1.3, 3 SDK DVD, 11 CRI CVFS/SFX,
  `__vt__igArenaMemoryPool`, `__vt__igMallocMemoryPool`,
  `s_igArenaMemoryPool`. `-RTTI off` confirmado (cero typeinfo; el RTTI del
  engine es el sistema runtime `igMetaObject`).
- Detector corregido en `scripts/dol_vtables.py`: `addi rD,rA(lo)` con
  rD≠rA no se capturaba antes (854 funciones con strings vs 179).
- REL: 3 nombres de T2 (`igAttrSet/igSwitch/igPointSpriteExt_getMetaObject`,
  tamaños 0x278/0x1C0/0x1C4 — shapes de ctor, no getMetaObject) colisionaban
  con los renames DOL y re-ligaban imports cross-module; revertidos a
  `fn_1_*`. Verificación byte-exacta completa verde (ambos hashes retail)
  y `ninja changes` limpio.
- Transferencia PS2: `include/ig/` (5 headers) + tabla de candidatos en
  `docs/PS2_TRANSFER.md` (`98e94b0`); fusión en `symbols.txt` pendiente.

## Siguiente paso

**Progress (round 5, 2026-12-08): 2.40 % matched (121,404 B code),
473 functions, 88/1435 units; data 1.63 %; both retail hashes green.**

Round 5:

- REL per-TU static initializer identified and modelled
  (`include/rel/float_statics.h`, `docs/GAME_FIRST_UNITS.md` §8).
  `rel_a33cc`, `rel_a3e2c` and `rel_a451c` are adopted.
- MSL/Runtime: abort_exit, ansi_fp, file_io, e_pow and the three Runtime
  units adopted; `ansi_files` extended down to 0x8007424C.
- SDK: ar, EXIBios, OSThread and the whole DVD library
  (.text 0x8016D79C..0x80171FD8).
- `scripts/verify_units.py`: 78/88 MATCH. The other 10 differ only in
  trailing data padding and link byte-exactly.
- Tool fixes: `scripts/sdk_unit.py` cached mask (it masked every word),
  `scripts/msl_fndiff.py` NameError.

Open (next round):

- `src/rel/rel_a48a0.cpp` (551/624 words) and `src/rel/rel_a5260.cpp`
  (495/573 words) are committed but not wired. Not matching: fn_1_A4970,
  fn_1_A4D38, fn_1_A4FC0 (register allocation, scheduling) and fn_1_A5884
  (stack order of two local boxes). Carves: `.ctors` 0x280/0x284,
  `.rodata` 0x14D70/0x14D80, `.bss` 0x24708..0x24720 (12 unreferenced bytes
  before the float statics) and 0x24AF8..0x24B04.

Round 4 (previous):

**Progress (round 4, 2026-12-08): 1.27 % matched (64,060 B code),
279 functions, 68/1406 units; data 1.26 %; both retail hashes green.**

Round 4 adopted 32 units (`scripts/verify_units.py` 65/68; the three left
are trailing alignment pads that link byte-exactly: OSContext/OSInterrupt
`.data`, OSError `.sdata`):

- 12 fdlibm Math units: stock sources + carves from each object's own
  relocation targets. The round-3 "merged constants" theory was wrong
  (`docs/MSL_TRANSFER.md`, round 4 note).
- 7 MSL stdio/string/mem units: `-inline auto,deferred` emits functions in
  **reverse definition order**; sources list them last-to-first. `strpbrk` is
  unreferenced and needs `force_active` in `config.yml` (mwld deadstrip).
- `sdk/card/CARDBios.c` (23 functions, 4,716 B); `sdk/os/OSError.c`,
  `sdk/ax/AXCL.c`, `AXSPB.c`, `AXAux.c` (30 functions, 5,952 B).
- 7 more MSL units with the same reverse-order fix (arith, buffer_io,
  critical_regions, direct_io, scanf, strtoul, wchar_io).
- `rel/rel_a33cc.cpp` (REL .text 0xA33CC..0xA3DFC, 20 functions, C++).
- `scripts/verify_units.py` now really masks relocations (it never did).

- **Verificación independiente obligatoria**: cada lote de worker se valida
  unidad a unidad (`scripts/verify_units.py`: objeto C vs target dtk, por
  sección, con masking de relocaciones). El lote MSL-2 del worker (48
  unidades) se quedó en 16 MSL_C + 2 Runtime reales; el resto se descartó
  con motivo. Nunca integrar un lote sin esta pasada.
- **Reglas de integración** (todas costaron un ciclo de debugging):
  `cflags_*` explícitas sin heredar flags duplicadas de base (mwcc usa la
  PRIMERA ocurrencia de `-inline`/`-str`); una unidad con statics posee sus
  slots `.sdata/.sbss` retail; símbolos dtk que cruzan carves se dividen;
  funciones referenciadas entre TUs deben ser globales en el objeto (no
  `static` en headers vendorizados); nombres duplicados (p.ej. `fclose`)
  rompen el link con objetos CW con `.comment` → renombrar.
- Carve rule: a carve may include a trailing pad only when the next
  fragment is at least as aligned (CARDBios `.sbss`); a wider carve before a
  less-aligned fragment shifts it (AXSPB `.bss` broke both hashes).
- Unowned-function rule: a C unit whose function nothing references needs
  `force_active` in `config/GCNE7D/config.yml`, or mwld deadstrips it.
- Compilador F2: cerrado a {2.5, 2.6, 2.7} (GC/2.7); juego en C++ con
  `-O4` sin `,p`; SDK con GC/1.2.5n; MSL con `mkdd_runtime` flags.

## REL: fuentes sin conectar (2026-12-08)

Comparación de `.text` contra `main.rel` (compilando cada fuente con las flags
de `rel_a451c.cpp`, enmascarando relocaciones). No se han verificado las demás
secciones ni el destino de las relocaciones.

| Fuente | `.text` | Palabras distintas |
|---|---|---|
| `rel/rel_a3e2c.cpp` | 0xA3E2C..0xA451C | 0: listo para conectar |
| `rel/rel_a48a0.cpp` | 0xA48A0..0xA5260 | 73: `fn_1_A4970` (8), `fn_1_A4D38` (60), `fn_1_A4FC0` (5) |
| `rel/rel_a5260.cpp` | 0xA5260..0xA5B54 | 78: solo `fn_1_A5884` |

Para conectar una unidad: pasos en `docs/GAME_FIRST_UNITS.md` §8.
