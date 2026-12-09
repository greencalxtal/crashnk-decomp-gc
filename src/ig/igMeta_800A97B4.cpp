// Engine unit .text 0x800A97B4..0x800A98D0: getMetaObject of a class
// (retail fn_800A97B4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239A80;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_800A98D0();
extern "C" char lbl_80207880[];
extern "C" void fn_800A96C8();
extern "C" void fn_800A6634();
extern "C" char lbl_80207878[];

extern "C" void fn_800A97B4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239A80, igMetaField_getMetaObject, fn_8001F6B0, fn_800A98D0, lbl_80207880, 0x34,
                (void*)fn_800A96C8, (void*)0, (void*)0, (void*)0, (void*)lbl_80207878);
    IG_META_RETURN(v, out)
}
