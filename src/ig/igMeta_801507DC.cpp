// Engine unit .text 0x801507DC..0x801508F8: getMetaObject of a class
// (retail fn_801507DC, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242880;
extern "C" void igDependencyOrderedList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80147C4C();
extern "C" igMetaObject* fn_801508F8();
extern "C" char lbl_802211D0[];
extern "C" void fn_80150624();
extern "C" void fn_8014A2CC();
extern "C" char lbl_802211C8[];

extern "C" void fn_801507DC(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242880, igDependencyOrderedList_getMetaObject, fn_80147C4C, fn_801508F8, lbl_802211D0, 0x1C,
                (void*)fn_80150624, (void*)0, (void*)0, (void*)0, (void*)lbl_802211C8);
    IG_META_RETURN(v, out)
}
