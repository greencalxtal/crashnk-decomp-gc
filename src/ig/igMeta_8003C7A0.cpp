// Engine unit .text 0x8003C7A0..0x8003C8BC: getMetaObject of a class
// (retail igGamecubeHostFile_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233030;
extern "C" void igFile_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8003BCFC();
extern "C" igMetaObject* fn_8003C8BC();
extern "C" char lbl_801F6590[];
extern "C" void fn_8003C618();
extern "C" void fn_8003C908();

extern "C" void igGamecubeHostFile_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233030, igFile_getMetaObject, fn_8003BCFC, fn_8003C8BC, lbl_801F6590, 0x38,
                (void*)fn_8003C618, (void*)0, (void*)fn_8003C908, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
