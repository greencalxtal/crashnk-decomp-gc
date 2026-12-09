// Engine unit .text 0x8014E3BC..0x8014E4E0: getMetaObject of a class
// (retail igHotKeyEventReceiver_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242840;
extern "C" void igEventReceiver_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8014D85C();
extern "C" igMetaObject* fn_8014E4E0();
extern "C" char lbl_80220C60[];
extern "C" void fn_8014E2CC();
extern "C" void fn_8014E52C();
extern "C" void fn_8014A2CC();
extern "C" char lbl_80220C58[];

extern "C" void igHotKeyEventReceiver_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242840, igEventReceiver_getMetaObject, fn_8014D85C, fn_8014E4E0, lbl_80220C60, 0xC,
                (void*)fn_8014E2CC, (void*)0, (void*)fn_8014E52C, (void*)0, (void*)lbl_80220C58);
    IG_META_RETURN(v, out)
}
