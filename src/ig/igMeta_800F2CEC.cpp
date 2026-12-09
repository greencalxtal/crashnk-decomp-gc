// Engine unit .text 0x800F2CEC..0x800F2E08: getMetaObject of a class
// (retail fn_800F2CEC, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023E710;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800F2E08();
extern "C" char lbl_802145D8[];
extern "C" void fn_800F2C5C();
extern "C" void fn_80125230();
extern "C" void fn_800F2E54();

extern "C" void fn_800F2CEC(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023E710, fn_80058D54, fn_80010750, fn_800F2E08, lbl_802145D8, 0x20,
                (void*)fn_800F2C5C, (void*)0, (void*)fn_800F2E54, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
