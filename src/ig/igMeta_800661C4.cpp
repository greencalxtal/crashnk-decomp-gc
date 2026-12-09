// Engine unit .text 0x800661C4..0x800662E8: getMetaObject of a class
// (retail igResource_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233990;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800662E8();
extern "C" char lbl_801FBCC4[];
extern "C" void fn_80065E98();
extern "C" void fn_80066334();
extern "C" char lbl_801FBCA8[];

extern "C" void igResource_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233990, fn_80058D54, fn_80010750, fn_800662E8, lbl_801FBCC4, 0x48,
                (void*)fn_80065E98, (void*)0, (void*)fn_80066334, (void*)0, (void*)lbl_801FBCA8);
    IG_META_RETURN(v, out)
}
