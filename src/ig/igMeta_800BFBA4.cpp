// Engine unit .text 0x800BFBA4..0x800BFCC0: getMetaObject of a class
// (retail igGamecubeImageConvert_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A448;
extern "C" void igImageConvert_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800BFD0C();
extern "C" igMetaObject* fn_800BFCC0();
extern "C" char lbl_80209EE0[];
extern "C" void fn_800BFAFC();
extern "C" void fn_800C7D3C();
extern "C" void fn_800BFD1C();

extern "C" void igGamecubeImageConvert_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A448, igImageConvert_getMetaObject, fn_800BFD0C, fn_800BFCC0, lbl_80209EE0, 0x8,
                (void*)fn_800BFAFC, (void*)0, (void*)fn_800BFD1C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
