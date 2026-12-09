// Engine unit .text 0x8014F6F8..0x8014F814: getMetaObject of a class
// (retail igOnOffModel_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242860;
extern "C" void igGuiComponentModel_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8014383C();
extern "C" igMetaObject* fn_8014F814();
extern "C" char lbl_80220EB8[];
extern "C" void fn_8014F5DC();
extern "C" void fn_8014A2CC();
extern "C" void fn_8014F860();

extern "C" void igOnOffModel_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242860, igGuiComponentModel_getMetaObject, fn_8014383C, fn_8014F814, lbl_80220EB8, 0x28,
                (void*)fn_8014F5DC, (void*)0, (void*)fn_8014F860, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
