// Engine unit .text 0x80027934..0x80027EB4: class registration boilerplate
// (13 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE5(fn_80027934, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F29C0, lbl_801F2968)
IG_ARK(fn_800279CC, fn_800279F4)
IG_GMO_FIELDS(fn_800279F4, lbl_80232B30, igObjectList_getMetaObject, fn_80023988, fn_80027B10, lbl_801F2950, 0x14, fn_80027934, lbl_801F2948)
IG_GETMETA(fn_80027B10, lbl_80232B30, fn_800279CC)
IG_GETTER_META(fn_80027B5C, lbl_80232B30)
IG_GETTER(fn_80027B6C, lbl_80232B28)
IG_INSTANTIATE(fn_80027B7C, fn_80027C3C, lbl_80232B38)
IG_CREATE3(fn_80027BBC, 0x14, __vt__10igDataList, lbl_801F2A80, lbl_801F2A2C)
IG_ARK(fn_80027C3C, fn_80027C64)
IG_GMO_INIT(fn_80027C64, lbl_80232B38, igDataList_getMetaObject, fn_8001EC98, fn_80027D80, lbl_801F2A18, 0x14, fn_80027BBC, fn_80027DCC)
IG_GETMETA(fn_80027D80, lbl_80232B38, fn_80027C3C)
IG_LIST_INIT(fn_80027DCC, lbl_80232B38, lbl_801F2A24, lbl_802339EC, fn_80066B8C, lbl_80232B3C)
IG_GETTER_META(fn_80027EA4, lbl_80232B38)
