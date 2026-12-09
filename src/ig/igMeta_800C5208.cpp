// Engine unit .text 0x800C5208..0x800C5324: getMetaObject of a class
// (retail fn_800C5208, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A9A0;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_800C5324();
extern "C" char lbl_8020CA98[];
extern "C" void fn_800C5108();
extern "C" void fn_800C7D3C();
extern "C" void fn_800C5370();

extern "C" void fn_800C5208(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A9A0, igNamedObject_getMetaObject, fn_8002A8B0, fn_800C5324, lbl_8020CA98, 0x18,
                (void*)fn_800C5108, (void*)0, (void*)fn_800C5370, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
