// Engine unit .text 0x80147DFC..0x80147F18: getMetaObject of a class
// (retail igFont_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802426B8;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_80147F18();
extern "C" char lbl_8021FA18[];
extern "C" void fn_80147F64();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021FA10[];

extern "C" void igFont_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 1, &lbl_802426B8, igNamedObject_getMetaObject, fn_8002A8B0, fn_80147F18, lbl_8021FA18, 0x1C,
                (void*)0, (void*)0, (void*)fn_80147F64, (void*)0, (void*)lbl_8021FA10);
    IG_META_RETURN(v, out)
}
