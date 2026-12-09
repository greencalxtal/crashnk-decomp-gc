// Engine unit .text 0x80045D08..0x80045E28: getMetaObject of a class
// (retail fn_80045D08, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233390;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_80045E28();
extern "C" char lbl_801F7B60[];
extern "C" void fn_80045C24();
extern "C" void fn_80045B6C();
extern "C" char lbl_801F7B58[];

extern "C" void fn_80045D08(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80233390, igMetaField_getMetaObject, fn_8001F6B0, fn_80045E28, lbl_801F7B60, 0x34,
                (void*)fn_80045C24, (void*)fn_80045B6C, (void*)0, (void*)0, (void*)lbl_801F7B58);
    IG_META_RETURN(v, out)
}
