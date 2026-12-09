// Engine unit .text 0x80021158..0x8002127C: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8002105C();
extern "C" void fn_800212D8();
extern "C" char lbl_801F13A8[];
IG_GMO_FULL(igCharArrayMetaField_getMetaObject, lbl_80232A30, fn_800217C0, fn_800212C8, fn_8002127C, lbl_801F13B0, 0x38, 0, fn_8002105C, 0, fn_800212D8, 0, lbl_801F13A8)
