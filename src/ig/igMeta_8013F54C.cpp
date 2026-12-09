// Engine unit .text 0x8013F54C..0x8013F668: getMetaObject of a class
// (retail igMersenneTwisterRandomNumber_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242570;
extern "C" void igRandomNumber_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8013F6B4();
extern "C" igMetaObject* fn_8013F668();
extern "C" char lbl_8021E6D0[];
extern "C" void fn_8013F4B0();
extern "C" void fn_801405BC();
extern "C" void fn_8013F6C4();

extern "C" void igMersenneTwisterRandomNumber_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801405BC();
    fn_80057240(&v[0], 0, &lbl_80242570, igRandomNumber_getMetaObject, fn_8013F6B4, fn_8013F668, lbl_8021E6D0, 0x9CC,
                (void*)fn_8013F4B0, (void*)0, (void*)fn_8013F6C4, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
