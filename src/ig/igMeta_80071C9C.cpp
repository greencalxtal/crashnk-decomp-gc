// Engine unit .text 0x80071C9C..0x80071DBC: getMetaObject of a class
// (retail fn_80071C9C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233D30;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_80071DBC();
extern "C" char lbl_801FD8D0[];
extern "C" void fn_80071BB8();
extern "C" void fn_80071B00();
extern "C" char lbl_801FD8C8[];

extern "C" void fn_80071C9C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80233D30, igMetaField_getMetaObject, fn_8001F6B0, fn_80071DBC, lbl_801FD8D0, 0x34,
                (void*)fn_80071BB8, (void*)fn_80071B00, (void*)0, (void*)0, (void*)lbl_801FD8C8);
    IG_META_RETURN(v, out)
}
