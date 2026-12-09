// Engine unit .text 0x801477BC..0x801478D0: getMetaObject of a class
// (retail igEventReceiver_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802426A8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_801478D0();
extern "C" char lbl_8021F8B8[];
extern "C" void fn_8014A2CC();
extern "C" void fn_8014772C();

extern "C" void igEventReceiver_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802426A8, fn_80058D54, fn_80010750, fn_801478D0, lbl_8021F8B8, 0x8,
                (void*)fn_8014772C, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
