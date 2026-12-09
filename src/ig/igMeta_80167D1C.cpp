// Engine unit .text 0x80167D1C..0x80167E48: getMetaObject of a class
// (retail fn_80167D1C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242910;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80167E48();
extern "C" char lbl_802248C4[];
extern "C" void fn_801679BC();
extern "C" void fn_80167E94();
extern "C" void fn_801682EC();
extern "C" void fn_801688C4();
extern "C" char lbl_80224890[];

extern "C" void fn_80167D1C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801688C4();
    fn_80057240(&v[0], 0, &lbl_80242910, fn_80058D54, fn_80010750, fn_80167E48, lbl_802248C4, 0x70,
                (void*)fn_801679BC, (void*)0, (void*)fn_80167E94, (void*)fn_801682EC, (void*)lbl_80224890);
    IG_META_RETURN(v, out)
}
