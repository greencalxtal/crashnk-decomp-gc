// Engine unit .text 0x80026F64..0x8002725C: class registration boilerplate
// (6 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE3(fn_80026F64, 0x14, __vt__10igDataList, lbl_801F2808, lbl_801F27B4)
IG_ARK(fn_80026FE4, igLongList_getMetaObject)
IG_GMO_INIT(igLongList_getMetaObject, lbl_80232B18, igDataList_getMetaObject, fn_8001EC98, fn_80027128, lbl_801F27A0, 0x14, fn_80026F64, fn_80027174)
IG_GETMETA(fn_80027128, lbl_80232B18, fn_80026FE4)
IG_LIST_INIT(fn_80027174, lbl_80232B18, lbl_801F27AC, lbl_802333FC, fn_800483D4, lbl_80232B1C)
IG_GETTER_META(fn_8002724C, lbl_80232B18)
