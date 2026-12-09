// Engine unit .text 0x8004AD04..0x8004AE28: getMetaObject of a class
// (retail igMallocMemoryPool_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233420;
extern "C" void igMemoryPool_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001C6E8();
extern "C" igMetaObject* fn_8004AE28();
extern "C" char lbl_801F848C[];
extern "C" void fn_8004ABE0();
extern "C" void fn_8004AE74();
extern "C" char lbl_801F8480[];

extern "C" void igMallocMemoryPool_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233420, igMemoryPool_getMetaObject, fn_8001C6E8, fn_8004AE28, lbl_801F848C, 0x68,
                (void*)fn_8004ABE0, (void*)0, (void*)fn_8004AE74, (void*)0, (void*)lbl_801F8480);
    IG_META_RETURN(v, out)
}
