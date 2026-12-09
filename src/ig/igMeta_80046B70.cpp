// Engine unit .text 0x80046B70..0x80046C84: getMetaObject of a class
// (retail igLibrary_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802333B8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80046C84();
extern "C" char lbl_801F7C18[];
extern "C" void fn_80046CD0();

extern "C" void igLibrary_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 1, &lbl_802333B8, fn_80058D54, fn_80010750, fn_80046C84, lbl_801F7C18, 0xC,
                (void*)0, (void*)0, (void*)fn_80046CD0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
