// Engine unit .text 0x800CD1F4..0x800CD308: getMetaObject of a class
// (retail igImageConvert_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AB80;
extern "C" void igImageUtils_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800CD308();
extern "C" igMetaObject* fn_800BFD38();
extern "C" char lbl_80210080[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800CD318();

extern "C" void igImageConvert_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023AB80, igImageUtils_getMetaObject, fn_800CD308, fn_800BFD38, lbl_80210080, 0x8,
                (void*)0, (void*)0, (void*)fn_800CD318, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
