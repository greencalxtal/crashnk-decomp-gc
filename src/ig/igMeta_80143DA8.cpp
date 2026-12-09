// Engine unit .text 0x80143DA8..0x80143ECC: getMetaObject of a class
// (retail igBoxAspect_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242610;
extern "C" void igGuiComponentAspect_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80140E88();
extern "C" igMetaObject* fn_80143ECC();
extern "C" char lbl_8021F114[];
extern "C" void fn_80143C78();
extern "C" void fn_80143F18();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021F108[];

extern "C" void igBoxAspect_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242610, igGuiComponentAspect_getMetaObject, fn_80140E88, fn_80143ECC, lbl_8021F114, 0x34,
                (void*)fn_80143C78, (void*)0, (void*)fn_80143F18, (void*)0, (void*)lbl_8021F108);
    IG_META_RETURN(v, out)
}
