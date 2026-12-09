// Engine unit .text 0x80067CD4..0x80067DF8: getMetaObject of a class
// (retail igStackMemoryPool_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802339F0;
extern "C" void igMemoryPool_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001C6E8();
extern "C" igMetaObject* fn_80067DF8();
extern "C" char lbl_801FC170[];
extern "C" void fn_80067BE4();
extern "C" void fn_80067E44();
extern "C" char lbl_801FC168[];

extern "C" void igStackMemoryPool_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_802339F0, igMemoryPool_getMetaObject, fn_8001C6E8, fn_80067DF8, lbl_801FC170, 0x30,
                (void*)fn_80067BE4, (void*)0, (void*)fn_80067E44, (void*)0, (void*)lbl_801FC168);
    IG_META_RETURN(v, out)
}
