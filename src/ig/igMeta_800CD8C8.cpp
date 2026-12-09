// Engine unit .text 0x800CD8C8..0x800CD9DC: getMetaObject of a class
// (retail igIndexArray_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AB90;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800C0038();
extern "C" char lbl_80210128[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800CD9DC();

extern "C" void igIndexArray_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023AB90, fn_80058D54, fn_80010750, fn_800C0038, lbl_80210128, 0x1C,
                (void*)0, (void*)0, (void*)fn_800CD9DC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
