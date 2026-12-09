// Engine unit .text 0x800243D8..0x8002450C: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_800243D8, lbl_80232A98, fn_80024294)
IG_LIST_INIT(fn_80024424, lbl_80232A98, lbl_801F1B44, lbl_80232A04, fn_8001F558, lbl_80232A9C)
IG_GETTER_META(fn_800244FC, lbl_80232A98)
