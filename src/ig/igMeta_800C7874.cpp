// Engine unit .text 0x800C7874..0x800C7980: getMetaObject of a class
// (retail fn_800C7874, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AA40;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_800C7980();
extern "C" void fn_800C7D3C();
extern "C" char lbl_8020D8F8[];

extern "C" void fn_800C7874(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023AA40, igNamedObject_getMetaObject, fn_8002A8B0, fn_800C7980, lbl_8020D8F8, 0xC,
                (void*)0, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
