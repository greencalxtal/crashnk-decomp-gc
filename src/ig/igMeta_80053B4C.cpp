// Engine unit .text 0x80053b4c..0x80053b9c: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

IG_INSTANTIATE_LAZY(fn_80053B4C, lbl_802335B0, fn_80053BE0)
