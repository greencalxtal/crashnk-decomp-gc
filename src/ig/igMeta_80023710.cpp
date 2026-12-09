// Engine unit .text 0x80023710..0x800239A8: class registration boilerplate
// (8 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER(fn_80023710, lbl_80232A60)
IG_INSTANTIATE(fn_80023720, fn_800237F8, lbl_80232A70)
IG_CREATE5(fn_80023760, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801F17D0, lbl_801F1778)
IG_ARK(fn_800237F8, fn_80023820)
IG_GMO_FIELDS(fn_80023820, lbl_80232A70, igObjectList_getMetaObject, fn_80023988, fn_8002393C, lbl_801F1760, 0x14, fn_80023760, lbl_801F1758)
IG_GETMETA(fn_8002393C, lbl_80232A70, fn_800237F8)
IG_GETTER(fn_80023988, lbl_80233838)
IG_GETTER_META(fn_80023998, lbl_80232A70)
