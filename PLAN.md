# PLAN — Decompilación matching de Crash Nitro Kart (GameCube, `GCNE7D`)

Documento vivo. Método copiado de `crashwoc-vita` (repo `greencalxtal/crashwoc-decomp-gc`,
rama `vita-port`): proyecto **dtk** reproducible, build matching medible, herramientas
de agente y un plan en fases. Este repo es la pata GameCube; el port a Vita será una
fase posterior y reutilizará el pipeline `ppc2c` de crashwoc-vita.

- Autor del plan: DeepSeek V4.1 Flash 1017 (2026-12-07).
- Ejecución: SubQ Savant 1.4 Free, por lotes de tareas con criterio de aceptación.
- Fuente del juego: copia original del usuario en
  `/mnt/linux_games/roms/gamecube/Crash Nitro Kart (USA)/Crash Nitro Kart (USA).nkit.iso`.
  **Nunca** se commitea ningún byte del juego (`orig/` va en `.gitignore`).

---

## 1. Hechos verificados (reconocimiento 2026-12-07)

### 1.1 Imagen

| Dato | Valor |
|---|---|
| Fichero | `Crash Nitro Kart (USA).nkit.iso` (1.442.787.328 B) |
| Game ID | `GCNE7D` (cabecera GCM válida en 0x0; el nombre `.nkit.iso` es engañoso) |
| Boot DOL | offset **0x1EC00**, tamaño **0x22C260** (2.277.984 B) |
| FST | offset **0x24AF00**, **6358** entradas de 12 B, tabla de strings en **0x25D908** |
| `main.dol` sha1 | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` |
| `main.rel` sha1 | `4a1c8e528035f18103d27bf77ce25026c8748e25` |

La imagen es un ISO "scrubbed" (NKit) pero **el contenido de los ficheros está intacto** y
la tabla de ficheros usa un formato propio que hay que respetar:

- Entrada de 12 B: `word0 = name_offset | (is_dir << 24)`, `word1 = offset absoluto en la
  imagen` (solo ficheros), `word2 = tamaño` (ficheros) o índice final exclusivo (dirs).
- Root = entrada 0 (`word2` = número de entradas).
- `main.rel` está en offset `0x4B16764`, tamaño `0x438308`.
- `velocity-gcn.dol` (offset `0xE1ACA34`) es **idéntico byte a byte** al boot DOL
  (mismo sha1), o sea el disco lleva una copia de su propio DOL como fichero.

### 1.2 Ejecutables

| Módulo | Formato | Compilador | `.text` | Notas |
|---|---|---|---|---|
| `main.dol` | DOL, entry `0x80005324` | Metrowerks CodeWarrior (TRK) | `0x1E0798` @ `0x80005980` | Runtime CW + engine `Velocity`; strings `ig*` con nombres de función y errores |
| `main.rel` | REL v3, module id 1, 22 secciones | Metrowerks CodeWarrior | `0x2F3170` (3,1 MB) | Código del juego; `.rodata` con nombres de tipos (`igBoolMetaField`, …) |

- `main.str` contiene `c:\velocity-build\temp.plf` → build de **Velocity/Alchemy**.
- `dtk dol config main.dol main.rel` ya genera un `config.yml` con módulo REL.
- `dtk dol split` (local 1.8.4) analiza ambos módulos: **22.049 funciones**, 1.285 objetos,
  asm, `ldscript.lcf`, `config.json`. El `rel merge` de 1.8.4 peta; usar **dtk v1.9.1**.
- Símbolos de recuperación: 584 strings `ig*` en el DOL (p. ej.
  `igArenaMemoryPool::checkHeap(E69): …`) y ~2.096 strings en el REL.
  No hay DWARF ni mapa de símbolos: los nombres se recuperan por xrefs de strings,
  vtables/RTTI (si existe), tablas del REL y comparación con el decomp de PS2.

### 1.3 Referencias externas útiles

- `YacaloX-Studios/cnk-decomp` (PS2): docs de `GFC/GOB`, `IGB v5`, `symbols.csv`,
  `logic_signatures.h`, `recovered_structs.h`. Mismo juego y mismo engine: sirve para
  nombres, firmas, structs y formatos, no para matching (otra CPU/compilador).
- `Cwf1997/crashnitrokart` (Xbox): vacío, solo README. Sin utilidad inmediata.
- `RayCarrot/CrashNitroKart-GBA-Decomp`: otro juego (GBA), no aplica.

---

## 2. Objetivo y definición de "hecho"

1. **Build matching**: `ninja` reconstruye `main.dol` y `main.rel` con **hash idéntico**
   al retail (primero desde el asm generado por dtk; después desde C).
2. **Cobertura**: funciones con C propio 100 % matching, con `ninja progress` /
   `objdiff` como fuente de verdad y `report.json` subido al CI.
3. **Nombres**: `symbols.txt` con nombres reales (engine, juego, libc) y `splits.txt`
   por unidad lógica, no `auto_*`.
4. **Port a Vita**: fase posterior, reutilizando crashwoc-vita (`ppc2c`, rama `vita-port`,
   `patches/DECOMP_COMMIT` apuntando a este repo). No se empieza hasta tener una base
   estable de DOL+REL.

---

## 3. Decisiones de arquitectura

- **D1 — Compilador**: CodeWarrior (Metrowerks), no ProDG. Hay que identificar la
  versión exacta por *sweep* de `mwcc` (la zip `compilers_20251118` trae varias) contra
  funciones conocidas del DOL (runtime `__start`/`memset`, luego `igArena*`).
  Flags de partida: `-O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
  -fp_contract on -str reuse -enum int -proc gekko`; REL además `-sdata 0 -sdata2 0`
  (ajustar con evidencia, nunca a ciegas).
- **D2 — Símbolos**: pipeline por capas: (a) strings/xrefs, (b) tablas del REL,
  (c) RTTI/vtables, (d) transferencia de nombres desde el decomp PS2, (e) revisión manual.
  `symbols.txt` es la fuente de verdad; DWARF no existe.
- **D3 — REL**: construir con `mwldeppc.exe` + `ldscript.lcf` que genera `dtk dol split`,
  o `dtk rel make` (ELF + PLF). El criterio es hash del REL, no solo del `.text`.
- **D4 — Orden**: baseline byte-exacto de **DOL + REL** desde el día 1; el matching de
  funciones empieza por runtime/libc y engine (`ig*`), luego juego.
- **D5 — Repo**: `main` es la rama de trabajo; commits pequeños y push a
  `origin/main` (privado). Nada de assets del juego.

---

## 4. Fases, tareas y criterios de aceptación

### F0 — Bootstrap (primer lote de ejecución)

- **T0.1 Extracción**
  - Implementar `scripts/extract_iso.py` (parser de la tabla descrita en §1.1, sin
    dependencias) que escriba `orig/GCNE7D/sys/main.dol`, `orig/GCNE7D/sys/main.rel`
    y un `orig/GCNE7D/files.txt`.
  - Verificar sha1 contra §1.1. `orig/` en `.gitignore`.
  - *Aceptación*: ambos sha1 coinciden; el script es idempotente y no necesita red.
- **T0.2 Toolchain** (descargas ya autorizadas, ~107 MB)
  - `dtk` v1.9.1 (linux-x86_64), `gc-wii-binutils` 2.42-2, `compilers_20251118`
    (`files.decomp.dev`), `wibo` 1.0.0, `objdiff-cli` v3.5.1.
  - Instalar en `build/tools/` y `build/compilers/` (gitignored) usando
    `tools/download_tool.py` (copiado de crashwoc) o `curl`.
  - *Aceptación*: `dtk --version` = 1.9.1; `powerpc-eabi-as/ld` funcionan;
    `mwcceppc.exe` arranca bajo `wibo`.
- **T0.3 Scaffold del repo**
  - Copiar de `crashwoc-vita/decomp`: `tools/` (project.py, normalize_splits.py,
    download_tool.py, ai_*.py, skills/, run_prodg_link.py, transform_dep.py),
    `include/` mínimo, `configure.py` como base y `AGENTS.md` adaptado.
  - `config/GCNE7D/{config.yml,splits.txt,symbols.txt,build.sha1}`.
  - `configure.py`: target `GCNE7D`, toolchain `mw` por defecto, módulos
    `main.dol` + `main.rel`, `linker_version`/`ldscript` de CW.
  - *Aceptación*: `python3 configure.py` sin errores y `ninja` genera un build vacío
    o con asm; `compile_commands.json`, `objdiff.json`, `build.ninja` presentes.
- **T0.4 Splits/símbolos iniciales**
  - `dtk dol config` + `dtk dol split` sobre DOL+REL → `config/GCNE7D/splits.txt`,
    `symbols.txt`, asm en `build/GCNE7D/asm/`.
  - Normalizar nombres de sección y comprobar que no hay solapes; `ninja progress`.
  - *Aceptación*: 100 % de bytes cubiertos por splits; sin símbolos duplicados;
    `report.json` generado.

### F1 — Baseline byte-exacto

- **T1.1** Enlazar los objetos asm generados y comparar `main.dol`/`main.rel` con retail
  (hash y, si falla, diff por sección). Ajustar `ldscript.lcf`, orden de unidades,
  `__start`/`.ctors`/`.dtors`, BSS y tablas de relocación del REL.
- **T1.2** `ninja baseline`, `ninja changes` y `tools/changes_fmt.py` operativos.
- *Aceptación*: build reproducible = retail sin tocar C; `ninja baseline` en verde.

### F2 — Identificación de compilador y flags

- **T2.1** Sweep de versiones `mwcc` con 3–5 funciones semilla (runtime + 2 `igArena*`
  + 1 función de juego) y flags candidatas; puntuar por bytes iguales/instrucciones.
- **T2.2** Fijar versión y flags en `configure.py`; documentar en `docs/TOOLCHAIN.md`.
- *Aceptación*: al menos una función no trivial 100 % matching desde C.

### F3 — Simbolización

- **T3.1** Extraer todos los strings `ig*`/`vv*`/asserts y ligarlos a las funciones que
  los referencian (xref de `lis/addi` o tabla de relocaciones).
- **T3.2** Analizar vtables/RTTI y tablas del REL; nombrar clases y métodos.
- **T3.3** Importar nombres/firmas/structs del decomp PS2 (`symbols.csv`,
  `logic_signatures.h`, `recovered_structs.h`) y marcar origen en `docs/SYMBOLS.md`.
- **T3.4** Sustituir `auto_*` por unidades reales (`engine/arena.c`, `game/kart.c`, …).
- *Aceptación*: ≥ 60 % de funciones con nombre (objetivo medible), 0 símbolos sin
  resolver en el enlazado, `splits.txt` estable.

### F4 — Matching por unidades

- Bucle por unidad con las reglas de crashwoc: una función cada vez, build de un solo
  objeto, medir, y a las 4 iteraciones sin mejora documentar bloqueo y pasar.
- Prioridad: `runtime`/libc → `igArena/igMemory/igObject/igMeta` → matemáticas →
  karts/física/IA → pista/HUD/menús/audio.
- *Aceptación*: progreso monótono en `report.json`; sin regresiones (`ninja changes`).

### F5 — CI y documentación

- Workflow de GitHub Actions con `ninja` + `report.json` (patrón doldecomp, como en
  crashwoc), `AGENTS.md` definitivo, `docs/` con formatos (enlazar docs del decomp PS2).

### F6 — Port a Vita (posterior)

- Crear `port/` reutilizando crashwoc-vita: `ppc2c`, `recomp.txt`, `patches/DECOMP_COMMIT`
  fijado a un commit de este repo, rama `vita-port`. Requisito: F1–F2 estables y una
  masa crítica de C matching en engine + runtime.

---

## 5. Riesgos y mitigaciones

| Riesgo | Mitigación |
|---|---|
| Versión de mwcc desconocida | Sweep sistemático; el DOL trae runtime CW reconocible; comparar bytes, no intuición |
| REL difícil de enlazar (secciones/relocs/PLF) | `dtk rel make`/`mwld + ldscript.lcf`; si falla, medir por función con objdiff y dejar el enlace como tarea separada |
| Sin símbolos ni DWARF | Strings + xrefs + PS2 + Ghidra/REA; nombrar solo con evidencia |
| 22k funciones | Por unidades y por prioridad; nunca "una función suelta al azar" |
| Imagen NKit atípica | Parser propio ya validado (§1.1); guardar `files.txt` con offsets/tamaños |
| Assets/IP | `orig/`, `build/`, `*.iso`, `*.dol`, `*.rel` siempre en `.gitignore` |

---

## 6. Estado

- [x] Reconocimiento del ISO, DOL, REL y referencias externas.
- [x] Plan inicial (este documento).
- [x] F0 Bootstrap (T0.1–T0.4): extracción, toolchain, scaffold dtk, splits.
- [x] F1 Baseline byte-exacto: `main.dol` y `main.rel` con sha1 retail.
- [x] F2 Identificación de compilador y flags: familia cerrada a {2.5, 2.6, 2.7} (`fn_800A70F4_mscale` 40/40 byte-perfect para el grupo; 2.0/2.0p1/1.3.x/3.0a* refutados). Representante elegido **GC/2.7** (coincide con el `mwld GC/2.7` del REL); los 3 son byte-idénticos en código. Flags `-O4,p` fijados. Ver `docs/TOOLCHAIN.md` rondas 4–5.
- [ ] F3… F6.

## 7. Bitácora

- 2026-12-07: creado el repo privado `greencalxtal/crashnk-decomp-gc`; reconocimiento;
  plan; autorizadas descargas y push a `origin/main`.
- 2026-12-07 (lote 1, SubQ Savant 1.4 Free): F0 completo; baseline DOL+REL
  byte-exacto; primera ronda del barrido `mwcc` (1.3.2–2.7 empatan).
- 2026-12-07 (lote 2): sweep con máscara de relocaciones; grupos de codegen
  identificados; `name_from_strings.py` + `docs/SYMBOLS.md` (179 candidatos).
- 2026-12-07 (lote F0): `scripts/extract_iso.py` valida ambos sha1; toolchain dtk 1.9.1,
  binutils 2.42, wibo 1.0.0, objdiff-cli 3.5.1, compilers 20251118; `configure.py` +
  `ninja` operativos; 22.049 funciones / 1.285 objetos cubiertos al 100 % por splits.
  Baseline: DOL byte-exacto con mwld GC/1.3.2; REL byte-exacto con mwld GC/2.7
  (1.3.2 no puede enlazar más de ~1170 objetos). El ELF del REL necesita `.text` en
  el índice de sección 3 (pads en `asm/pad_sections.s`) y 2 relocs HA/LO recuperadas
  con `add_relocations`. Detalle en `docs/STATUS.md`.
- 2026-12-07 (lote 3): T1 aplicados 56 renombrados string-xref de alta confianza;
  T2 inventario del decomp PS2 (`symbols.csv` casi inútil: 13.916/14.439 stubs; los
  métodos de pool `trimArenaBlock/free/realloc/memoryOperation/dump/…` son **código
  muerto** en GC — strings sin referencia alguna); primeros 198 símbolos del REL
  (handlers de eventos + `_getMetaObject`) con `symbols_rel.txt` + filtro
  (`tools/filter_rel_symbols.py`, dtk 1.9.1 no puede parsear entradas REL de
  secciones no `.text`/`.bss` antes del análisis).
- 2026-12-07 (lote 3, F2): semilla C de `igArenaMemoryPool::getMemorySize`
  (`tools/seeds/igArena_getMemorySize.c`, DOL `.text:0x8001B128`, 0x158 B — la más
  pequeña de las `igArena*` ya nombradas; el rango 0x74–0x100 solo tiene candidatos
  sin nombre). Reconstrucción fiel lograda: bitfields `{pad4:4,size:20,f24:7,bit:1}` +
  `{extra:12,eflag:4}` u16, tamaño = `size + (extra << 20)`, magia de prefijo debug
  `0x5556AAAF`, test `p[-1]` como bitfield u8 `== 1`, test de bloque como bitfield
  1-bit `== 0` (¡no `!(x)` — cwcc canoniza el `!`), reasignación del parámetro
  in situ (el `subf` escribe el registro de la variable), brazo de dos campos fuera
  de línea con `bne`. Estado: **26/86 words (185/344 bytes)**, idéntico en los 4
  grupos de codegen (1.3.2/2.0/2.5/2.7) — la función no discrimina la familia; los
  deltas restantes son empates de asignación de registros (`sz`→r4 vs r3,
  `blk`→r3 vs r5) y el orden `lwz r0,0x70(r3)` en el prólogo. Candidata sigue
  siendo GC/1.3.2 (runtime MSL 77/78 + mwld 1.3.2 byte-exacto). Siguiente
  discriminador: código FP/switch del engine (los grupos difieren ahí).
- 2026-12-07 (lote 3, F4): primer objeto C matching: `src/runtime/__mem.c`
  (memset/__fill_mem/memcpy de MSL) integrado en `configure.py` con unidad nombrada
  en `splits.txt` (`runtime/__mem.c`); DOL sigue byte-exacto con el objeto C
  enlazado. Progreso: 1/1286 ficheros.
- 2026-12-07 (lote 4): F2 cerrado a {2.5,2.6,2.7}: ronda 4 (`fn_8008AB80`,
  ≥2.0, refuta 1.3.x) y ronda 5 (`fn_800A70F4_mscale`, 40/40 byte-perfect solo
  para 2.5–2.7; refuta 2.0/2.0p1). `configure.py` movido a `mw_version GC/2.7`
  para los objetos C; `ninja` verde, `__mem.c` sin regresión (3 funciones,
  1/1286 unidades). F3 sweep 2: 401 renames DOL (getMetaObject ×356, libpng,
  zlib, DVD, CRI, vtables) + corrección de 3 sobreatribuciones T2 del REL que
  rompían el enlace (colisión DOL/REL, ver `docs/SYMBOLS.md`). Transferencia
  PS2: headers `include/ig/` + candidatos en `docs/PS2_TRANSFER.md`.
