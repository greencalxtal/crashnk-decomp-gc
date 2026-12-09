// Engine unit .text 0x80020E64..0x80020EC0: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_80020E64, lbl_80232FF0, fn_8003AC20)
IG_GETTER(fn_80020EB0, lbl_80232B20)
