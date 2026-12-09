// Engine unit .text 0x80072FF0..0x80073110: getMetaObject of a class
// (retail fn_80072FF0, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233D60;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_80073110();
extern "C" char lbl_801FDD48[];
extern "C" void fn_80072F0C();
extern "C" void fn_80072E54();
extern "C" char lbl_801FDD40[];

extern "C" void fn_80072FF0(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80233D60, igMetaField_getMetaObject, fn_8001F6B0, fn_80073110, lbl_801FDD48, 0x34,
                (void*)fn_80072F0C, (void*)fn_80072E54, (void*)0, (void*)0, (void*)lbl_801FDD40);
    IG_META_RETURN(v, out)
}
