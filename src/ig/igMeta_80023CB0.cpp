// Engine unit .text 0x80023CB0..0x80023DCC: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_80023E18();
extern "C" char lbl_801F19A8[];
IG_GMO_FULL(igContext_getMetaObject, lbl_80232A80, fn_80058D54, fn_80010750, fn_80023DCC, lbl_801F19B4, 0x14, 1, 0, 0, fn_80023E18, 0, lbl_801F19A8)
