// Engine unit .text 0x80024548..0x80024840: class registration boilerplate
// (6 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE3(fn_80024548, 0x14, __vt__10igDataList, lbl_801F1C60, lbl_801F1C0C)
IG_ARK(fn_800245C8, igCharList_getMetaObject)
IG_GMO_INIT(igCharList_getMetaObject, lbl_80232AA0, igDataList_getMetaObject, fn_8001EC98, fn_8002470C, lbl_801F1BF8, 0x14, fn_80024548, fn_80024758)
IG_GETMETA(fn_8002470C, lbl_80232AA0, fn_800245C8)
IG_LIST_INIT(fn_80024758, lbl_80232AA0, lbl_801F1C04, lbl_80232A44, fn_80021798, lbl_80232AA4)
IG_GETTER_META(fn_80024830, lbl_80232AA0)
