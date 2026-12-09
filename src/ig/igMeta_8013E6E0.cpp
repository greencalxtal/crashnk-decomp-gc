// Engine unit .text 0x8013E6E0..0x8013E7FC: getMetaObject of a class
// (retail igMatrixObject_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242550;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8013E7FC();
extern "C" char lbl_8021E398[];
extern "C" void fn_8013E648();
extern "C" void fn_801405BC();
extern "C" void fn_8013E848();

extern "C" void igMatrixObject_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801405BC();
    fn_80057240(&v[0], 0, &lbl_80242550, fn_80058D54, fn_80010750, fn_8013E7FC, lbl_8021E398, 0x48,
                (void*)fn_8013E648, (void*)0, (void*)fn_8013E848, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
