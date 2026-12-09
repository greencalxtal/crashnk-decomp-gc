// Engine unit .text 0x8003F058..0x8003F17C: getMetaObject of a class
// (retail igGamecubeThread_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233088;
extern "C" void igThread_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8003F1C8();
extern "C" igMetaObject* fn_8003F17C();
extern "C" char lbl_801F6BE8[];
extern "C" void fn_8003EF04();
extern "C" void fn_8003F1D8();
extern "C" char lbl_801F6BE0[];

extern "C" void igGamecubeThread_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233088, igThread_getMetaObject, fn_8003F1C8, fn_8003F17C, lbl_801F6BE8, 0x388,
                (void*)fn_8003EF04, (void*)0, (void*)fn_8003F1D8, (void*)0, (void*)lbl_801F6BE0);
    IG_META_RETURN(v, out)
}
