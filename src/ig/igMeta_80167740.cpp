// Engine unit .text 0x80167740..0x80167864: getMetaObject of a class
// (retail igWindowResizeEventReceiver_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242908;
extern "C" void igEventReceiver_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8014D85C();
extern "C" igMetaObject* fn_80167864();
extern "C" char lbl_802247D0[];
extern "C" void fn_801676A4();
extern "C" void fn_801678B0();
extern "C" void fn_801688C4();
extern "C" char lbl_802247C8[];

extern "C" void igWindowResizeEventReceiver_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801688C4();
    fn_80057240(&v[0], 0, &lbl_80242908, igEventReceiver_getMetaObject, fn_8014D85C, fn_80167864, lbl_802247D0, 0xC,
                (void*)fn_801676A4, (void*)0, (void*)fn_801678B0, (void*)0, (void*)lbl_802247C8);
    IG_META_RETURN(v, out)
}
