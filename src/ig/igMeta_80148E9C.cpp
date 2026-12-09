// Engine unit .text 0x80148E9C..0x80148FB0: getMetaObject of a class
// (retail igGuiComponentController_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242708;
extern "C" void igView_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80144304();
extern "C" igMetaObject* fn_80148FB0();
extern "C" char lbl_8021FCD0[];
extern "C" void fn_8014A2CC();
extern "C" void fn_80148E00();

extern "C" void igGuiComponentController_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242708, igView_getMetaObject, fn_80144304, fn_80148FB0, lbl_8021FCD0, 0xC,
                (void*)fn_80148E00, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
