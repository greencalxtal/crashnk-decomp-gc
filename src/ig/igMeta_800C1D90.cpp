// Engine unit .text 0x800C1D90..0x800C1EB4: getMetaObject of a class
// (retail igGamecubePointSpriteExt_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A698;
extern "C" void igPointSpriteExt_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800C1F00();
extern "C" igMetaObject* fn_800C1EB4();
extern "C" char lbl_8020A88C[];
extern "C" void fn_800C1B14();
extern "C" void fn_800C1F10();
extern "C" void fn_800C7D3C();
extern "C" char lbl_8020A880[];

extern "C" void igGamecubePointSpriteExt_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A698, igPointSpriteExt_getMetaObject, fn_800C1F00, fn_800C1EB4, lbl_8020A88C, 0x1FC,
                (void*)fn_800C1B14, (void*)0, (void*)fn_800C1F10, (void*)0, (void*)lbl_8020A880);
    IG_META_RETURN(v, out)
}
