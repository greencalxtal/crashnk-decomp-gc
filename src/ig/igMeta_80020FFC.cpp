// Engine unit .text 0x80020FFC..0x8002105C: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER_META(fn_80020FFC, lbl_80232A30)
IG_GETTER(fn_8002100C, lbl_80232A34)
IG_INSTANTIATE(fn_8002101C, fn_80021130, lbl_80232A30)
