// Engine unit .text 0x80023208..0x80023314: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GMO_FULL(igContextExt_getMetaObject, lbl_80232A58, igContext_getMetaObject, fn_80023360, fn_80023314, lbl_801F1690, 0x14, 1, 0, 0, 0, 0, 0)
