// Engine unit .text 0x8014C1B4..0x8014C2C8: getMetaObject of a class
// (retail igWindowSizeObserver_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802427A8;
extern "C" void igView_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80144304();
extern "C" igMetaObject* fn_8014C2C8();
extern "C" char lbl_80220578[];
extern "C" void fn_8014A2CC();
extern "C" void fn_8014C118();

extern "C" void igWindowSizeObserver_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802427A8, igView_getMetaObject, fn_80144304, fn_8014C2C8, lbl_80220578, 0xC,
                (void*)fn_8014C118, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
