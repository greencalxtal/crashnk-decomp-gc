// Engine unit .text 0x80145338..0x8014544C: getMetaObject of a class
// (retail igColorChanger_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242640;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8014544C();
extern "C" char lbl_8021F4A0[];
extern "C" void fn_8014A2CC();
extern "C" void fn_801452A8();

extern "C" void igColorChanger_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242640, fn_80058D54, fn_80010750, fn_8014544C, lbl_8021F4A0, 0x8,
                (void*)fn_801452A8, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
