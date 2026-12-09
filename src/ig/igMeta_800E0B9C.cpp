// Engine unit .text 0x800E0B9C..0x800E0CB8: getMetaObject of a class
// (retail igVisualContext_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023B010;
extern "C" void igContext_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80023360();
extern "C" igMetaObject* fn_800C3FE4();
extern "C" char lbl_8021233C[];
extern "C" void fn_800E0CB8();
extern "C" void fn_800C7D3C();
extern "C" char lbl_80212328[];

extern "C" void igVisualContext_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023B010, igContext_getMetaObject, fn_80023360, fn_800C3FE4, lbl_8021233C, 0x138,
                (void*)0, (void*)0, (void*)fn_800E0CB8, (void*)0, (void*)lbl_80212328);
    IG_META_RETURN(v, out)
}
