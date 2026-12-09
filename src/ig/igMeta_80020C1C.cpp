// Engine unit .text 0x80020C1C..0x80020CA8: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE4(fn_80020C1C, 0x14, __vt__10igDataList, lbl_801F1268, lbl_801F1214, lbl_801F1190)
