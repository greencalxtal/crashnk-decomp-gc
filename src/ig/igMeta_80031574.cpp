// Engine unit .text 0x80031574..0x80031690: getMetaObject of a class
// (retail igElfFile_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80232C48;
extern "C" void igProgramFile_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800316DC();
extern "C" igMetaObject* fn_80031690();
extern "C" char lbl_801F4668[];
extern "C" void fn_80031440();
extern "C" void fn_800316EC();

extern "C" void igElfFile_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80232C48, igProgramFile_getMetaObject, fn_800316DC, fn_80031690, lbl_801F4668, 0x64,
                (void*)fn_80031440, (void*)0, (void*)fn_800316EC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
