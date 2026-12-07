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
(el REL usa `GC/2.7` por el límite de objetos; ver `docs/STATUS.md`).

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
