// ig unit .text 0x8012BDE8-0x8012BFB0 (fn_8012BDE8, 456 bytes)
// Field-table initialiser of one class: fills six meta fields (flag byte at
// +0x34, value at +0x38 or a byte at +0x3C) with two lazily created pool
// pointers (lbl_802392D0 and lbl_80241FF0, each filled from the engine
// globals' pool at +0x34 on first use), then hands the name, slot and offset
// tables to fn_80056738.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" igMetaField* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_800566BC(igMetaObject* meta, void* creators, igS32 count);
extern "C" void fn_80056738(igMetaObject* meta, void* names, void* slots, void* offsets, igS32 first);
extern "C" igMetaObject* lbl_80241FC8;
extern "C" char lbl_8021BEB0[];
extern "C" void* lbl_802392D0;
extern "C" void* lbl_80241FF0;
extern "C" void* fn_800575B0(void* pool);

extern "C" void fn_8012BDE8() {
    char* base = lbl_8021BEB0;
    igMetaObject* meta = lbl_80241FC8;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 6);

    igMetaField* f = fn_80056674(meta, first);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)f + 0x38) = lbl_802392D0;
    *(igU8*)((char*)f + 0x34) = 1;

    f = fn_80056674(meta, first + 1);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)f + 0x38) = lbl_802392D0;
    *(igU8*)((char*)f + 0x3C) = 0;

    f = fn_80056674(meta, first + 2);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)f + 0x38) = lbl_802392D0;
    *(igU8*)((char*)f + 0x34) = 1;

    f = fn_80056674(meta, first + 5);
    if (lbl_80241FF0 == 0)
        lbl_80241FF0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)f + 0x38) = lbl_80241FF0;
    *(igU8*)((char*)f + 0x34) = 1;

    fn_80056738(meta, base + 0x88, base + 0xA0, base + 0xB8, first);
}
