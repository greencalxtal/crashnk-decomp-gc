// Engine unit .text 0x80029950..0x80029A6C: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8002980C();
extern "C" char lbl_801F2C50[];
IG_GMO_FULL(fn_80029950, lbl_80232B60, igCompoundMetaField_getMetaObject, fn_8001EC88, fn_80029A6C, lbl_801F2C58, 0x38, 0, fn_8002980C, 0, 0, 0, lbl_801F2C50)
