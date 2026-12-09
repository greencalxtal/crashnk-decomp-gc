// Engine unit .text 0x8009DFA8..0x8009E0C4: getMetaObject of a class
// (retail igControllerManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239820;
extern "C" void igEventProducer_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8009E110();
extern "C" igMetaObject* fn_8009E0C4();
extern "C" char lbl_80204BE0[];
extern "C" void fn_8009E120();
extern "C" void fn_8009EEB0();
extern "C" char lbl_80204BD8[];

extern "C" void igControllerManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8009EEB0();
    fn_80057240(&v[0], 1, &lbl_80239820, igEventProducer_getMetaObject, fn_8009E110, fn_8009E0C4, lbl_80204BE0, 0xC,
                (void*)0, (void*)0, (void*)fn_8009E120, (void*)0, (void*)lbl_80204BD8);
    IG_META_RETURN(v, out)
}
