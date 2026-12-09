// Engine unit .text 0x801089D4..0x80108AF8: getMetaObject of a class
// (retail igCompressedAnimationSequenceQS_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023F8A0;
extern "C" void igAnimationSequence_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80108B44();
extern "C" igMetaObject* fn_80108AF8();
extern "C" char lbl_802175C8[];
extern "C" void fn_80108870();
extern "C" void fn_80108B54();
extern "C" void fn_80125230();
extern "C" char lbl_802175C0[];

extern "C" void igCompressedAnimationSequenceQS_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023F8A0, igAnimationSequence_getMetaObject, fn_80108B44, fn_80108AF8, lbl_802175C8, 0x40,
                (void*)fn_80108870, (void*)0, (void*)fn_80108B54, (void*)0, (void*)lbl_802175C0);
    IG_META_RETURN(v, out)
}
