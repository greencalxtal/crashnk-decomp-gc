// Engine unit .text 0x80024214..0x800243D8: igBoolList class registration
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE3(fn_80024214, 0x14, __vt__10igDataList, lbl_801F1BA0, lbl_801F1B4C)
IG_ARK(fn_80024294, igBoolList_getMetaObject)
IG_GMO_INIT(igBoolList_getMetaObject, lbl_80232A98, igDataList_getMetaObject, fn_8001EC98, fn_800243D8, lbl_801F1B38, 0x14, fn_80024214, fn_80024424)
