// Engine unit .text 0x80146280..0x801463A4: getMetaObject of a class
// (retail igDefaultAspect_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242690;
extern "C" void igGuiComponentAspect_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80140E88();
extern "C" igMetaObject* fn_801463A4();
extern "C" char lbl_8021F788[];
extern "C" void fn_80146184();
extern "C" void fn_801463F0();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021F780[];

extern "C" void igDefaultAspect_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242690, igGuiComponentAspect_getMetaObject, fn_80140E88, fn_801463A4, lbl_8021F788, 0x2C,
                (void*)fn_80146184, (void*)0, (void*)fn_801463F0, (void*)0, (void*)lbl_8021F780);
    IG_META_RETURN(v, out)
}
