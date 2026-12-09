// Engine unit .text 0x8002CABC..0x8002CBD8: getMetaObject of a class
// (retail fn_8002CABC, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80232C00;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_8002CBD8();
extern "C" char lbl_801F3730[];
extern "C" void fn_8002C9D0();
extern "C" char lbl_801F3728[];

extern "C" void fn_8002CABC(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80232C00, igMetaField_getMetaObject, fn_8001F6B0, fn_8002CBD8, lbl_801F3730, 0x34,
                (void*)fn_8002C9D0, (void*)0, (void*)0, (void*)0, (void*)lbl_801F3728);
    IG_META_RETURN(v, out)
}
