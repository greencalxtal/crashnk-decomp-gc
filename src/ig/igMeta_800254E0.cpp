// Engine unit .text 0x800254E0..0x80025818: class registration boilerplate
// (7 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_INSTANTIATE(fn_800254E0, fn_800255A0, lbl_80232AC8)
IG_CREATE3(fn_80025520, 0x14, __vt__10igDataList, lbl_801F2034, lbl_801F1FE0)
IG_ARK(fn_800255A0, igPointerList_getMetaObject)
IG_GMO_INIT(igPointerList_getMetaObject, lbl_80232AC8, igDataList_getMetaObject, fn_8001EC98, fn_800256E4, lbl_801F1FC8, 0x14, fn_80025520, fn_80025730)
IG_GETMETA(fn_800256E4, lbl_80232AC8, fn_800255A0)
IG_LIST_INIT(fn_80025730, lbl_80232AC8, lbl_801F1FD8, lbl_80233934, fn_80060C3C, lbl_80232ACC)
IG_GETTER_META(fn_80025808, lbl_80232AC8)
