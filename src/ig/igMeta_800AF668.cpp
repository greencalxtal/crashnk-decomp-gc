// Engine unit .text 0x800AF668..0x800AF784: getMetaObject of a class
// (retail fn_800AF668, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239BF0;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_800AF784();
extern "C" char lbl_802081B0[];
extern "C" void fn_800AF57C();
extern "C" void fn_800A6634();
extern "C" char lbl_802081A8[];

extern "C" void fn_800AF668(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239BF0, igMetaField_getMetaObject, fn_8001F6B0, fn_800AF784, lbl_802081B0, 0x34,
                (void*)fn_800AF57C, (void*)0, (void*)0, (void*)0, (void*)lbl_802081A8);
    IG_META_RETURN(v, out)
}
