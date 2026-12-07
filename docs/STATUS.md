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

## Siguiente paso

F2: la semilla `igArenaMemoryPool::getMemorySize` no discrimina la familia
1.3.2–2.7 (los 4 grupos de codegen generan código idéntico para ella a 26/86
words). Siguiente discriminador: una función FP/switch del engine, donde los
grupos difieren (ver `docs/TOOLCHAIN.md`). F4 avanzado: primer objeto C
matching (`src/runtime/__mem.c`).
