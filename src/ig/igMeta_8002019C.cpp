// Engine unit .text 0x8002019C..0x800202C0: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_80020084();
extern "C" void fn_8002030C();
extern "C" char lbl_801F10C8[];
IG_GMO_FULL(igCallStackTable_getMetaObject, lbl_80232A08, fn_80058D54, fn_80010750, fn_800202C0, lbl_801F10D4, 0x18, 0, fn_80020084, 0, fn_8002030C, 0, lbl_801F10C8)
