// Engine unit .text 0x800234A0..0x80023630: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_ARK(fn_800234A0, igContextExtInfo_getMetaObject)
IG_GMO_INIT(igContextExtInfo_getMetaObject, lbl_80232A60, fn_80058D54, fn_80010750, fn_800235E4, lbl_801F16A0, 0x14, fn_800233B0, fn_80023630)
IG_GETMETA(fn_800235E4, lbl_80232A60, fn_800234A0)
