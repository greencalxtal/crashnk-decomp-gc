// Engine unit .text 0x80027298..0x800278F8: class registration boilerplate
// (13 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_INSTANTIATE(fn_80027298, fn_80027358, lbl_80232B20)
IG_CREATE3(fn_800272D8, 0x14, __vt__10igDataList, lbl_801F1268, lbl_801F1214)
IG_ARK(fn_80027358, igUnsignedIntList_getMetaObject)
IG_GMO_INIT(igUnsignedIntList_getMetaObject, lbl_80232B20, igDataList_getMetaObject, fn_8001EC98, fn_8002749C, lbl_801F2860, 0x14, fn_800272D8, fn_800274E8)
IG_GETMETA(fn_8002749C, lbl_80232B20, fn_80027358)
IG_LIST_INIT(fn_800274E8, lbl_80232B20, lbl_801F2874, lbl_80233D34, fn_80071C74, lbl_80232B24)
IG_INSTANTIATE(fn_800275C0, fn_80027680, lbl_80232B28)
IG_CREATE3(fn_80027600, 0x14, __vt__10igDataList, lbl_801F28F0, lbl_801F289C)
IG_ARK(fn_80027680, igUnsignedShortList_getMetaObject)
IG_GMO_INIT(igUnsignedShortList_getMetaObject, lbl_80232B28, igDataList_getMetaObject, fn_8001EC98, fn_800277C4, lbl_801F2880, 0x14, fn_80027600, fn_80027810)
IG_GETMETA(fn_800277C4, lbl_80232B28, fn_80027680)
IG_LIST_INIT(fn_80027810, lbl_80232B28, lbl_801F2894, lbl_80233D64, fn_80072FC8, lbl_80232B2C)
IG_GETTER_META(fn_800278E8, lbl_80232B28)
