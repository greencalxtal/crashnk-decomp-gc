// Engine unit .text 0x8003D55C..0x8003D678: getMetaObject of a class
// (retail igGamecubeSemaphore_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233050;
extern "C" void fn_800666D4(igMetaObject**);
extern "C" igU32 fn_8003D6C4();
extern "C" igMetaObject* fn_8003D678();
extern "C" char lbl_801F68A8[];
extern "C" void fn_8003D440();
extern "C" void fn_8003D6D4();

extern "C" void igGamecubeSemaphore_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233050, fn_800666D4, fn_8003D6C4, fn_8003D678, lbl_801F68A8, 0x24,
                (void*)fn_8003D440, (void*)0, (void*)fn_8003D6D4, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
