// Engine unit .text 0x80024BF0..0x80024F28: class registration boilerplate
// (7 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_INSTANTIATE(fn_80024BF0, fn_80024CB0, lbl_80232AB0)
IG_CREATE3(fn_80024C30, 0x14, __vt__10igDataList, lbl_801F1DE8, lbl_801F1D94)
IG_ARK(fn_80024CB0, igFloatList_getMetaObject)
IG_GMO_INIT(igFloatList_getMetaObject, lbl_80232AB0, igDataList_getMetaObject, fn_8001EC98, fn_80024DF4, lbl_801F1D80, 0x14, fn_80024C30, fn_80024E40)
IG_GETMETA(fn_80024DF4, lbl_80232AB0, fn_80024CB0)
IG_LIST_INIT(fn_80024E40, lbl_80232AB0, lbl_801F1D8C, lbl_80232FE4, fn_8003A334, lbl_80232AB4)
IG_GETTER_META(fn_80024F18, lbl_80232AB0)
