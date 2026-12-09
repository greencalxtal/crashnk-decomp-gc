// Engine unit .text 0x80027EF0..0x80028178: class registration boilerplate
// (7 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_INSTANTIATE(fn_80027EF0, fn_80027FC8, lbl_80232B40)
IG_CREATE5(fn_80027F30, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F2B48, lbl_801F2AF0)
IG_ARK(fn_80027FC8, fn_80027FF0)
IG_GMO_FIELDS(fn_80027FF0, lbl_80232B40, igObjectList_getMetaObject, fn_80023988, fn_8002810C, lbl_801F2AE0, 0x14, fn_80027F30, lbl_801F2AD8)
IG_GETMETA(fn_8002810C, lbl_80232B40, fn_80027FC8)
IG_GETTER_META(fn_80028158, lbl_80232B40)
IG_GETTER(fn_80028168, lbl_80232B38)
