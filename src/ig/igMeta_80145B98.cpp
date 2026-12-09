// Engine unit .text 0x80145B98..0x80145CBC: getMetaObject of a class
// (retail igDefaultAspectElement_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242660;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80145CBC();
extern "C" char lbl_8021F528[];
extern "C" void fn_80145A4C();
extern "C" void fn_80145D08();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021F518[];

extern "C" void igDefaultAspectElement_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242660, fn_80058D54, fn_80010750, fn_80145CBC, lbl_8021F528, 0x20,
                (void*)fn_80145A4C, (void*)0, (void*)fn_80145D08, (void*)0, (void*)lbl_8021F518);
    IG_META_RETURN(v, out)
}
