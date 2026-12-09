// Engine unit .text 0x800241E4..0x80024214: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER(fn_800241E4, lbl_802336D0)
IG_GETTER(fn_800241F4, lbl_802337FC)
IG_GETTER(fn_80024204, lbl_80232A80)
