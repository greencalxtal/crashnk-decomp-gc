// Engine unit .text 0x8009E278..0x8009E38C: getMetaObject of a class
// (retail igController_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239828;
extern "C" void igEventProducer_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8009E110();
extern "C" igMetaObject* fn_8009E38C();
extern "C" char lbl_80204C18[];
extern "C" void fn_8009EEB0();
extern "C" void fn_8009E3D8();

extern "C" void igController_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8009EEB0();
    fn_80057240(&v[0], 1, &lbl_80239828, igEventProducer_getMetaObject, fn_8009E110, fn_8009E38C, lbl_80204C18, 0x10,
                (void*)0, (void*)0, (void*)fn_8009E3D8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
