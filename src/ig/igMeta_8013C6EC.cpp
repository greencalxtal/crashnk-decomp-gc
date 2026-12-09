// Engine unit .text 0x8013C6EC..0x8013C800: getMetaObject of a class
// (retail igVertexArrayHelper_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802424F0;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8013C800();
extern "C" char lbl_8021DEB0[];
extern "C" void fn_80125230();
extern "C" void fn_8013C65C();

extern "C" void igVertexArrayHelper_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802424F0, fn_80058D54, fn_80010750, fn_8013C800, lbl_8021DEB0, 0x8,
                (void*)fn_8013C65C, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
