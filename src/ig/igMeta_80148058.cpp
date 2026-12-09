// Engine unit .text 0x80148058..0x80148174: getMetaObject of a class
// (retail igGeometryElement_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802426D0;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80148174();
extern "C" char lbl_8021FA9C[];
extern "C" void fn_801481C0();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021FA90[];

extern "C" void igGeometryElement_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 1, &lbl_802426D0, fn_80058D54, fn_80010750, fn_80148174, lbl_8021FA9C, 0x2C,
                (void*)0, (void*)0, (void*)fn_801481C0, (void*)0, (void*)lbl_8021FA90);
    IG_META_RETURN(v, out)
}
