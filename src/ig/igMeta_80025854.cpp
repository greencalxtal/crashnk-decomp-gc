// Engine unit .text 0x80025854..0x80025B9C: class registration boilerplate
// (9 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE5(fn_80025854, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F20FC, lbl_801F20A4)
IG_ARK(fn_800258EC, fn_80025914)
IG_GMO_FIELDS(fn_80025914, lbl_80232AD0, igObjectList_getMetaObject, fn_80023988, fn_80025A30, lbl_801F2090, 0x14, fn_80025854, lbl_801F2088)
IG_GETMETA(fn_80025A30, lbl_80232AD0, fn_800258EC)
IG_GETTER_META(fn_80025A7C, lbl_80232AD0)
IG_GETTER(fn_80025A8C, lbl_80232AC8)
IG_INSTANTIATE(fn_80025A9C, fn_80025B74, lbl_80232AD8)
IG_CREATE5(fn_80025ADC, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F21C4, lbl_801F216C)
IG_ARK(fn_80025B74, igMetaObjectList_getMetaObject)
