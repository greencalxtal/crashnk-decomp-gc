// Engine unit .text 0x80021578..0x80021598: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER(fn_80021578, lbl_80232A40)
IG_GETTER(fn_80021588, lbl_80232A44)
