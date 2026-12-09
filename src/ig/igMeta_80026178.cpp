// Engine unit .text 0x80026178..0x80026764: class registration boilerplate
// (16 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_80026178, lbl_80232AE8, fn_8002603C)
IG_GETTER_META(fn_800261C4, lbl_80232AE8)
IG_GETTER(fn_800261D4, lbl_802335F8)
IG_CREATE5(fn_800261E4, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F2420, lbl_801F23C8)
IG_ARK(fn_8002627C, fn_800262A4)
IG_GMO_FIELDS(fn_800262A4, lbl_80232AF0, igObjectList_getMetaObject, fn_80023988, fn_800263C0, lbl_801F23B8, 0x14, fn_800261E4, lbl_801F23B0)
IG_GETMETA(fn_800263C0, lbl_80232AF0, fn_8002627C)
IG_GETTER_META(fn_8002640C, lbl_80232AF0)
IG_GETTER_META(fn_8002641C, lbl_80232AF8)
IG_INSTANTIATE(fn_8002642C, fn_800264EC, lbl_80232AF8)
IG_CREATE3(fn_8002646C, 0x14, __vt__10igDataList, lbl_801F24E0, lbl_801F248C)
IG_ARK(fn_800264EC, igIntList_getMetaObject)
IG_GMO_INIT(igIntList_getMetaObject, lbl_80232AF8, igDataList_getMetaObject, fn_8001EC98, fn_80026630, lbl_801F2478, 0x14, fn_8002646C, fn_8002667C)
IG_GETMETA(fn_80026630, lbl_80232AF8, fn_800264EC)
IG_LIST_INIT(fn_8002667C, lbl_80232AF8, lbl_801F2484, lbl_80233394, fn_80045CE0, lbl_80232AFC)
IG_GETTER_META(fn_80026754, lbl_80232AF8)
