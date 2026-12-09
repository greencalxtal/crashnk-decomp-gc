// Engine unit .text 0x80088070..0x8008818C: getMetaObject of a class
// (retail igAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802392B8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8008818C();
extern "C" char lbl_801FECC0[];
extern "C" void fn_800881D8();
extern "C" void fn_80088EC4();
extern "C" void fn_80088270();

extern "C" void igAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 1, &lbl_802392B8, fn_80058D54, fn_80010750, fn_8008818C, lbl_801FECC0, 0xC,
                (void*)0, (void*)0, (void*)fn_800881D8, (void*)fn_80088270, (void*)0);
    IG_META_RETURN(v, out)
}
