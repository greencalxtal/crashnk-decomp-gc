// Engine unit .text 0x8002127C..0x800212D8: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_8002127C, lbl_80232A30, fn_80021130)
IG_GETTER(fn_800212C8, lbl_80232A40)
