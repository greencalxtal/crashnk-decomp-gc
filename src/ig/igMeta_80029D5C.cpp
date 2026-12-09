// Engine unit .text 0x80029D5C..0x8002A074: class registration boilerplate
// (8 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER(fn_80029D5C, lbl_80232B60)
IG_GETTER_META(fn_80029D6C, lbl_80232B64)
IG_CREATE3(fn_80029D7C, 0x14, __vt__10igDataList, lbl_801F2DD8, lbl_801F2D84)
IG_ARK(fn_80029DFC, igDependencyList_getMetaObject)
IG_GMO_INIT(igDependencyList_getMetaObject, lbl_80232B68, igDataList_getMetaObject, fn_8001EC98, fn_80029F40, lbl_801F2D68, 0x14, fn_80029D7C, fn_80029F8C)
IG_GETMETA(fn_80029F40, lbl_80232B68, fn_80029DFC)
IG_LIST_INIT(fn_80029F8C, lbl_80232B68, lbl_801F2D7C, lbl_80232B64, fn_80029928, lbl_80232B6C)
IG_GETTER_META(fn_8002A064, lbl_80232B68)
