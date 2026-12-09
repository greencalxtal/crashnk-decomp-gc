// Engine unit .text 0x8002A5F8..0x8002A648: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER_META(fn_8002A5F8, lbl_80232B88)
IG_INSTANTIATE(fn_8002A608, fn_8002A720, lbl_80232B88)
