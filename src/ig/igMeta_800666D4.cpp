// Engine unit .text 0x800666D4..0x800667E8: getMetaObject of a class
// (retail fn_800666D4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802339E0;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_8003D7A0();
extern "C" char lbl_801FBF00[];
extern "C" void fn_800667E8();

extern "C" void fn_800666D4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 1, &lbl_802339E0, igNamedObject_getMetaObject, fn_8002A8B0, fn_8003D7A0, lbl_801FBF00, 0xC,
                (void*)0, (void*)0, (void*)fn_800667E8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
