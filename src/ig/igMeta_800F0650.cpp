// Engine unit .text 0x800F0650..0x800F077C: getMetaObject of a class
// (retail fn_800F0650, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023E668;
extern "C" void igAnimationSystem_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800F07C8();
extern "C" igMetaObject* fn_800F077C();
extern "C" char lbl_80213D00[];
extern "C" void fn_800F045C();
extern "C" void fn_800F07D8();
extern "C" void fn_800F0A7C();
extern "C" void fn_80125230();
extern "C" char lbl_80213CF0[];

extern "C" void fn_800F0650(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023E668, igAnimationSystem_getMetaObject, fn_800F07C8, fn_800F077C, lbl_80213D00, 0x40,
                (void*)fn_800F045C, (void*)0, (void*)fn_800F07D8, (void*)fn_800F0A7C, (void*)lbl_80213CF0);
    IG_META_RETURN(v, out)
}
