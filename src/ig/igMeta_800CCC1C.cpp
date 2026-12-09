// Engine unit .text 0x800CCC1C..0x800CCD28: getMetaObject of a class
// (retail igMemoryImage_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AB70;
extern "C" void fn_800CC74C(igMetaObject**);
extern "C" igU32 fn_800CCBE4();
extern "C" igMetaObject* fn_800CCD28();
extern "C" void fn_800C7D3C();
extern "C" char lbl_80210060[];

extern "C" void igMemoryImage_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023AB70, fn_800CC74C, fn_800CCBE4, fn_800CCD28, lbl_80210060, 0x5C,
                (void*)0, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
