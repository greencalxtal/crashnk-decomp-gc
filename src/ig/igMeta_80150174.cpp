// Engine unit .text 0x80150174..0x80150290: getMetaObject of a class
// (retail igRenderer_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242870;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80150290();
extern "C" char lbl_802210D0[];
extern "C" void fn_801502DC();
extern "C" void fn_8014A2CC();
extern "C" char lbl_802210C8[];

extern "C" void igRenderer_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 1, &lbl_80242870, fn_80058D54, fn_80010750, fn_80150290, lbl_802210D0, 0xC,
                (void*)0, (void*)0, (void*)fn_801502DC, (void*)0, (void*)lbl_802210C8);
    IG_META_RETURN(v, out)
}
