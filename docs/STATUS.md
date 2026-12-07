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

**Progreso: 3/1291 unidades, 552 B code matcheados, 6/22049 funciones.**
**Nombres reales: ~960** (56 F3-1 + 401 F3-2 + 68 MSL + 354 SDK), cubriendo
~245 KB de código identificado (≈4.8 % del total).

- Transferencia MSL (`5af9484`): 112 funciones byte-idénticas vs
  `doldecomp/mkdd` (CC0, GC/2.7 + runtime flags propias de CNK). 68 renames
  aplicados + 2 unidades C nuevas (`__va_arg.c`, `rand.c` — esta posee su
  slot `.sdata` de `next`). Extender en orden del doc: runtime.c →
  string/arith/mem → fdlibm → printf/scanf/ansi_fp (con deriva de versión).
- Transferencia SDK (`33add9f`): 354 renames + 128 confirmaciones; SDK
  identificado como **2003 era-MKDD** (40 funciones DVD/CARD matchean solo
  vs mkdd). Fase 2: portar fuentes de los repos SDK (dvd/card/os/si/exi/vi)
  para las ~1.700 funciones SDK no byte-idénticas.
- Compilador F2: cerrado a {2.5, 2.6, 2.7} con GC/2.7 como representante.
  `#pragma fp_contract off` a nivel de fuente para las funciones de
  matrices; discriminador 2.5-vs-2.6 disponible si aparece una unidad con
  bitfields mixtos (ver `docs/MWEPPC_NOTES.md`).
- Pendientes: 12 copias estáticas MSL duplicadas (`memset`/`fwrite`/`printf`)
  con `scope:local`; re-atribuir los 3 `fn_1_*` del REL (candidatos a ctor);
  common BSS del REL antes de escribir unidades C de juego.
