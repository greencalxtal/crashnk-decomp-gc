// Engine unit .text 0x8007264C..0x8007276C: getMetaObject of a class
// (retail fn_8007264C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233D48;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_8007276C();
extern "C" char lbl_801FDB10[];
extern "C" void fn_80072568();
extern "C" void fn_800724B0();
extern "C" char lbl_801FDB08[];

extern "C" void fn_8007264C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80233D48, igMetaField_getMetaObject, fn_8001F6B0, fn_8007276C, lbl_801FDB10, 0x34,
                (void*)fn_80072568, (void*)fn_800724B0, (void*)0, (void*)0, (void*)lbl_801FDB08);
    IG_META_RETURN(v, out)
}
