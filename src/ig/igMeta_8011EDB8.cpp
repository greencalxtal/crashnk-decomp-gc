// Engine unit .text 0x8011EDB8..0x8011EEDC: getMetaObject of a class
// (retail igPlanarShadowShader_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240E60;
extern "C" void igAttrSet_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800FA9A8();
extern "C" igMetaObject* fn_8011EEDC();
extern "C" char lbl_8021A178[];
extern "C" void fn_8011E970();
extern "C" void fn_8011EF28();
extern "C" void fn_80125230();
extern "C" char lbl_8021A158[];

extern "C" void igPlanarShadowShader_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80240E60, igAttrSet_getMetaObject, fn_800FA9A8, fn_8011EEDC, lbl_8021A178, 0x70,
                (void*)fn_8011E970, (void*)0, (void*)fn_8011EF28, (void*)0, (void*)lbl_8021A158);
    IG_META_RETURN(v, out)
}
