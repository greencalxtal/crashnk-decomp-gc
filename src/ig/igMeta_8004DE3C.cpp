// Engine unit .text 0x8004DE3C..0x8004DF60: getMetaObject of a class
// (retail fn_8004DE3C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802334A8;
extern "C" void igFile_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8003BCFC();
extern "C" igMetaObject* fn_8004DF60();
extern "C" char lbl_801F8B98[];
extern "C" void fn_8004DCB4();
extern "C" void fn_8004DFAC();
extern "C" void fn_8004E048();

extern "C" void fn_8004DE3C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_802334A8, igFile_getMetaObject, fn_8003BCFC, fn_8004DF60, lbl_801F8B98, 0x3C,
                (void*)fn_8004DCB4, (void*)0, (void*)fn_8004DFAC, (void*)fn_8004E048, (void*)0);
    IG_META_RETURN(v, out)
}
