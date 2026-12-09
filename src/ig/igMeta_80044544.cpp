// Engine unit .text 0x80044544..0x80044670: getMetaObject of a class
// (retail fn_80044544, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233274;
extern "C" void fn_8002BDDC(igMetaObject**);
extern "C" igU32 fn_800446BC();
extern "C" igMetaObject* fn_80044670();
extern "C" char lbl_801F6EC0[];
extern "C" void fn_800440F8();
extern "C" void fn_800446CC();
extern "C" void fn_80044D48();
extern "C" char lbl_801F6EA8[];

extern "C" void fn_80044544(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233274, fn_8002BDDC, fn_800446BC, fn_80044670, lbl_801F6EC0, 0x10C,
                (void*)fn_800440F8, (void*)0, (void*)fn_800446CC, (void*)fn_80044D48, (void*)lbl_801F6EA8);
    IG_META_RETURN(v, out)
}
