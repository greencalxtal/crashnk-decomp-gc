// Engine unit .text 0x800267A0..0x80026F28: class registration boilerplate
// (18 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE5(fn_800267A0, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F25AC, lbl_801F2554)
IG_ARK(fn_80026838, fn_80026860)
IG_GMO_FIELDS(fn_80026860, lbl_80232B00, igObjectList_getMetaObject, fn_80023988, fn_8002697C, lbl_801F2540, 0x14, fn_800267A0, lbl_801F2538)
IG_GETMETA(fn_8002697C, lbl_80232B00, fn_80026838)
IG_GETTER_META(fn_800269C8, lbl_80232B00)
IG_GETTER(fn_800269D8, lbl_80233838)
IG_CREATE5(fn_800269E8, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F267C, lbl_801F2624)
IG_ARK(fn_80026A80, fn_80026AA8)
IG_GMO_FIELDS(fn_80026AA8, lbl_80232B08, igObjectList_getMetaObject, fn_80023988, fn_80026BC4, lbl_801F2610, 0x14, fn_800269E8, lbl_801F2608)
IG_GETMETA(fn_80026BC4, lbl_80232B08, fn_80026A80)
IG_GETTER_META(fn_80026C10, lbl_80232B08)
IG_GETTER(fn_80026C20, lbl_80233B20)
IG_CREATE3(fn_80026C30, 0x14, __vt__10igDataList, lbl_801F2748, lbl_801F26F4)
IG_ARK(fn_80026CB0, igUnsignedLongList_getMetaObject)
IG_GMO_INIT(igUnsignedLongList_getMetaObject, lbl_80232B10, igDataList_getMetaObject, fn_8001EC98, fn_80026DF4, lbl_801F26D8, 0x14, fn_80026C30, fn_80026E40)
IG_GETMETA(fn_80026DF4, lbl_80232B10, fn_80026CB0)
IG_LIST_INIT(fn_80026E40, lbl_80232B10, lbl_801F26EC, lbl_80233D4C, fn_80072624, lbl_80232B14)
IG_GETTER_META(fn_80026F18, lbl_80232B10)
