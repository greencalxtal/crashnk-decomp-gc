// Engine unit .text 0x80068968..0x80068A8C: getMetaObject of a class
// (retail igStandardQueue_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233A18;
extern "C" void igQueue_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80068A8C();
extern "C" igMetaObject* fn_80060364();
extern "C" char lbl_801FC318[];
extern "C" void fn_800687C8();
extern "C" void fn_80068A9C();
extern "C" char lbl_801FC310[];

extern "C" void igStandardQueue_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233A18, igQueue_getMetaObject, fn_80068A8C, fn_80060364, lbl_801FC318, 0x2C,
                (void*)fn_800687C8, (void*)0, (void*)fn_80068A9C, (void*)0, (void*)lbl_801FC310);
    IG_META_RETURN(v, out)
}
