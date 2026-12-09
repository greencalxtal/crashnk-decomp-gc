// Engine unit .text 0x80025CB0..0x80026064: class registration boilerplate
// (12 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_80025CB0, lbl_80232AD8, fn_80025B74)
IG_GETTER_META(fn_80025CFC, lbl_80232AD8)
IG_GETTER(fn_80025D0C, lbl_80233650)
IG_CREATE5(fn_80025D1C, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F2298, lbl_801F2240)
IG_ARK(fn_80025DB4, fn_80025DDC)
IG_GMO_FIELDS(fn_80025DDC, lbl_80232AE0, igObjectList_getMetaObject, fn_80023988, fn_80025EF8, lbl_801F2228, 0x14, fn_80025D1C, lbl_801F2220)
IG_GETMETA(fn_80025EF8, lbl_80232AE0, fn_80025DB4)
IG_GETTER_META(fn_80025F44, lbl_80232AE0)
IG_GETTER_META(fn_80025F54, lbl_80232AD8)
IG_INSTANTIATE(fn_80025F64, fn_8002603C, lbl_80232AE8)
IG_CREATE5(fn_80025FA4, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F2358, lbl_801F2300)
IG_ARK(fn_8002603C, fn_80026064)
