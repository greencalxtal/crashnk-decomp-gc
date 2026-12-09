// Engine unit .text 0x80023A30..0x80023CB0: class registration boilerplate
// (8 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER(fn_80023A30, lbl_80232A60)
IG_CREATE5(fn_80023A40, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F194C, lbl_801F18F4)
IG_ARK(fn_80023AD8, fn_80023B00)
IG_GMO_FIELDS(fn_80023B00, lbl_80232A78, igObjectList_getMetaObject, fn_80023988, fn_80023C1C, lbl_801F18E0, 0x14, fn_80023A40, lbl_801F18D8)
IG_GETMETA(fn_80023C1C, lbl_80232A78, fn_80023AD8)
IG_GETTER_META(fn_80023C68, lbl_80232A78)
IG_GETTER(fn_80023C78, lbl_80232A58)
IG_ARK(fn_80023C88, igContext_getMetaObject)
