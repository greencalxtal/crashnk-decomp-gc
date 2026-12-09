// Engine unit .text 0x80136478..0x801365A4: getMetaObject of a class
// (retail fn_80136478, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802424C0;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_801365A4();
extern "C" char lbl_8021DD18[];
extern "C" void fn_80136394();
extern "C" void fn_801365F0();
extern "C" void fn_801366D4();
extern "C" void fn_80125230();
extern "C" char lbl_8021DD10[];

extern "C" void fn_80136478(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802424C0, fn_80058D54, fn_80010750, fn_801365A4, lbl_8021DD18, 0x20,
                (void*)fn_80136394, (void*)0, (void*)fn_801365F0, (void*)fn_801366D4, (void*)lbl_8021DD10);
    IG_META_RETURN(v, out)
}
