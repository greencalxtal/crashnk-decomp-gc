// Engine unit .text 0x80024F64..0x800254A4: class registration boilerplate
// (12 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_CREATE5(fn_80024F64, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F1EB0, lbl_801F1E58)
IG_ARK(fn_80024FFC, fn_80025024)
IG_GMO_FIELDS(fn_80025024, lbl_80232AB8, igObjectList_getMetaObject, fn_80023988, fn_80025140, lbl_801F1E48, 0x14, fn_80024F64, lbl_801F1E40)
IG_GETMETA(fn_80025140, lbl_80232AB8, fn_80024FFC)
IG_GETTER_META(fn_8002518C, lbl_80232AB8)
IG_GETTER(fn_8002519C, lbl_80232AB0)
IG_CREATE3(fn_800251AC, 0x14, __vt__10igDataList, lbl_801F1F74, lbl_801F1F20)
IG_ARK(fn_8002522C, igDoubleList_getMetaObject)
IG_GMO_INIT(igDoubleList_getMetaObject, lbl_80232AC0, igDataList_getMetaObject, fn_8001EC98, fn_80025370, lbl_801F1F08, 0x14, fn_800251AC, fn_800253BC)
IG_GETMETA(fn_80025370, lbl_80232AC0, fn_8002522C)
IG_LIST_INIT(fn_800253BC, lbl_80232AC0, lbl_801F1F18, lbl_80232C04, fn_8002CA94, lbl_80232AC4)
IG_GETTER_META(fn_80025494, lbl_80232AC0)
