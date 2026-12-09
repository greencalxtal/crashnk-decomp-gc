// Engine unit .text 0x8001C69C..0x8001C6F8: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_8001C69C, lbl_80232948, fn_8001C550)
IG_GETTER(fn_8001C6E8, lbl_80233500)
