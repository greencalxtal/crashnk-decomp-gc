// Engine unit .text 0x80047A08..0x80047B2C: getMetaObject of a class
// (retail igLocationTable_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802333C8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80047B2C();
extern "C" char lbl_801F7DA0[];
extern "C" void fn_80047888();
extern "C" void fn_80047B78();
extern "C" char lbl_801F7D90[];

extern "C" void igLocationTable_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_802333C8, fn_80058D54, fn_80010750, fn_80047B2C, lbl_801F7DA0, 0x20,
                (void*)fn_80047888, (void*)0, (void*)fn_80047B78, (void*)0, (void*)lbl_801F7D90);
    IG_META_RETURN(v, out)
}
