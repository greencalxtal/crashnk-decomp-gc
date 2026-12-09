// Engine unit .text 0x800320D8..0x80032200: getMetaObject of a class
// (retail fn_800320D8, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80232C80;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_80032200();
extern "C" char lbl_801F49D0[];
extern "C" void fn_80031FF4();
extern "C" void fn_80031F3C();
extern "C" void fn_80032210();
extern "C" char lbl_801F49C8[];

extern "C" void fn_800320D8(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80232C80, igMetaField_getMetaObject, fn_8001F6B0, fn_80032200, lbl_801F49D0, 0x38,
                (void*)fn_80031FF4, (void*)fn_80031F3C, (void*)fn_80032210, (void*)0, (void*)lbl_801F49C8);
    IG_META_RETURN(v, out)
}
