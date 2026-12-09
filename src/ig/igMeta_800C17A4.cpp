// Engine unit .text 0x800C17A4..0x800C18C8: getMetaObject of a class
// (retail igGamecubeMultiTextureExt_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A670;
extern "C" void igMultiTextureExt_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800C1914();
extern "C" igMetaObject* fn_800C18C8();
extern "C" char lbl_8020A140[];
extern "C" void fn_800C1638();
extern "C" void fn_800C1924();
extern "C" void fn_800C7D3C();
extern "C" char lbl_8020A138[];

extern "C" void igGamecubeMultiTextureExt_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A670, igMultiTextureExt_getMetaObject, fn_800C1914, fn_800C18C8, lbl_8020A140, 0x98,
                (void*)fn_800C1638, (void*)0, (void*)fn_800C1924, (void*)0, (void*)lbl_8020A138);
    IG_META_RETURN(v, out)
}
