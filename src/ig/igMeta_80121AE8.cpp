// Engine unit .text 0x80121AE8..0x80121C0C: getMetaObject of a class
// (retail igSceneInfo_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802413B0;
extern "C" void igInfo_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80058064();
extern "C" igMetaObject* fn_80121C0C();
extern "C" char lbl_8021A54C[];
extern "C" void fn_801218F8();
extern "C" void fn_80121C58();
extern "C" void fn_80125230();
extern "C" char lbl_8021A538[];

extern "C" void igSceneInfo_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802413B0, igInfo_getMetaObject, fn_80058064, fn_80121C0C, lbl_8021A54C, 0x40,
                (void*)fn_801218F8, (void*)0, (void*)fn_80121C58, (void*)0, (void*)lbl_8021A538);
    IG_META_RETURN(v, out)
}
