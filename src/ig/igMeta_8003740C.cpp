// Engine unit .text 0x8003740C..0x80037530: getMetaObject of a class
// (retail igEventTracker_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80232EC0;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80037530();
extern "C" char lbl_801F52FC[];
extern "C" void fn_800370E0();
extern "C" void fn_8003757C();
extern "C" char lbl_801F52E0[];

extern "C" void igEventTracker_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80232EC0, fn_80058D54, fn_80010750, fn_80037530, lbl_801F52FC, 0x2528,
                (void*)fn_800370E0, (void*)0, (void*)fn_8003757C, (void*)0, (void*)lbl_801F52E0);
    IG_META_RETURN(v, out)
}
