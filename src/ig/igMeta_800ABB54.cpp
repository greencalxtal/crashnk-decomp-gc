// Engine unit .text 0x800ABB54..0x800ABC70: getMetaObject of a class
// (retail igRay_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239A98;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800ABC70();
extern "C" char lbl_802079A8[];
extern "C" void fn_800ABAC4();
extern "C" void fn_800A6634();
extern "C" void fn_800ABCBC();

extern "C" void igRay_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239A98, fn_80058D54, fn_80010750, fn_800ABC70, lbl_802079A8, 0x24,
                (void*)fn_800ABAC4, (void*)0, (void*)fn_800ABCBC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
