// Engine unit .text 0x80147AE4..0x80147C00: getMetaObject of a class
// (retail fn_80147AE4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802426B0;
extern "C" void igDependencyOrderedList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80147C4C();
extern "C" igMetaObject* fn_80147C00();
extern "C" char lbl_8021F950[];
extern "C" void fn_8014792C();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021F948[];

extern "C" void fn_80147AE4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802426B0, igDependencyOrderedList_getMetaObject, fn_80147C4C, fn_80147C00, lbl_8021F950, 0x1C,
                (void*)fn_8014792C, (void*)0, (void*)0, (void*)0, (void*)lbl_8021F948);
    IG_META_RETURN(v, out)
}
