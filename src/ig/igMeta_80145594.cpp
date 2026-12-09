// Engine unit .text 0x80145594..0x801456B0: getMetaObject of a class
// (retail igBasicColorChanger_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242648;
extern "C" void igColorChanger_getMetaObject(igMetaObject**);
extern "C" igU32 fn_801456FC();
extern "C" igMetaObject* fn_801456B0();
extern "C" char lbl_8021F4B0[];
extern "C" void fn_801454D8();
extern "C" void fn_8014A2CC();
extern "C" void fn_8014570C();

extern "C" void igBasicColorChanger_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242648, igColorChanger_getMetaObject, fn_801456FC, fn_801456B0, lbl_8021F4B0, 0x58,
                (void*)fn_801454D8, (void*)0, (void*)fn_8014570C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
