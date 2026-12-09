// Engine unit .text 0x8014F3A0..0x8014F4C4: getMetaObject of a class
// (retail igModel_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242858;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8014F4C4();
extern "C" char lbl_80220E98[];
extern "C" void fn_8014F2BC();
extern "C" void fn_8014F510();
extern "C" void fn_8014A2CC();
extern "C" char lbl_80220E90[];

extern "C" void igModel_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242858, fn_80058D54, fn_80010750, fn_8014F4C4, lbl_80220E98, 0xC,
                (void*)fn_8014F2BC, (void*)0, (void*)fn_8014F510, (void*)0, (void*)lbl_80220E90);
    IG_META_RETURN(v, out)
}
