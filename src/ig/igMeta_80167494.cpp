// Engine unit .text 0x80167494..0x801675B0: getMetaObject of a class
// (retail igViewportResizedMessage_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802428F8;
extern "C" void fn_80169DF0(igMetaObject**);
extern "C" igU32 fn_801675FC();
extern "C" igMetaObject* fn_801675B0();
extern "C" char lbl_802246D8[];
extern "C" void fn_801673F8();
extern "C" void fn_801688C4();
extern "C" void fn_8016760C();

extern "C" void igViewportResizedMessage_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801688C4();
    fn_80057240(&v[0], 0, &lbl_802428F8, fn_80169DF0, fn_801675FC, fn_801675B0, lbl_802246D8, 0x18,
                (void*)fn_801673F8, (void*)0, (void*)fn_8016760C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
