// Engine unit .text 0x80148978..0x80148A94: getMetaObject of a class
// (retail igGuiComponentAspect_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802426F8;
extern "C" void igView_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80144304();
extern "C" igMetaObject* fn_80148A94();
extern "C" char lbl_8021FBE8[];
extern "C" void fn_80148AE0();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021FBE0[];

extern "C" void igGuiComponentAspect_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 1, &lbl_802426F8, igView_getMetaObject, fn_80144304, fn_80148A94, lbl_8021FBE8, 0x28,
                (void*)0, (void*)0, (void*)fn_80148AE0, (void*)0, (void*)lbl_8021FBE0);
    IG_META_RETURN(v, out)
}
