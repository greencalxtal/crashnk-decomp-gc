// Engine unit .text 0x8009DB88..0x8009DCAC: getMetaObject of a class
// (retail igVisualContextAttrDefaultManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239818;
extern "C" void igAttrDefaultManager_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8008D9D8();
extern "C" igMetaObject* fn_8009DCAC();
extern "C" char lbl_80204B30[];
extern "C" void fn_8009DA98();
extern "C" void fn_8009DCF8();
extern "C" void fn_80088EC4();
extern "C" char lbl_80204B28[];

extern "C" void igVisualContextAttrDefaultManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239818, igAttrDefaultManager_getMetaObject, fn_8008D9D8, fn_8009DCAC, lbl_80204B30, 0xC,
                (void*)fn_8009DA98, (void*)0, (void*)fn_8009DCF8, (void*)0, (void*)lbl_80204B28);
    IG_META_RETURN(v, out)
}
