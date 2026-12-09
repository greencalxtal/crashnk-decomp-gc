// Engine unit .text 0x80151F14..0x80152030: getMetaObject of a class
// (retail igView_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802428C0;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80152030();
extern "C" char lbl_802216D0[];
extern "C" void fn_8015207C();
extern "C" void fn_8014A2CC();
extern "C" char lbl_802216C8[];

extern "C" void igView_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 1, &lbl_802428C0, fn_80058D54, fn_80010750, fn_80152030, lbl_802216D0, 0xC,
                (void*)0, (void*)0, (void*)fn_8015207C, (void*)0, (void*)lbl_802216C8);
    IG_META_RETURN(v, out)
}
