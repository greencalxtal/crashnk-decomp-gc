// Engine unit .text 0x800BC8E0..0x800BC9A0: fn_800BC8E0, registers a field of the
// engine meta object g (lbl_8023A310) and binds the shared type object to it.
// Same shape as fn_801502DC (ig_801502dc.cpp), with the string table lbl_802095D0.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023A310;
extern char lbl_802095D0[];
extern void* lbl_80232F98;
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

extern "C" void fn_800BC8E0() {
    void* g = lbl_8023A310;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_802095D0 + 0x18, 1);
    void* obj = fn_80056674(g, n);
    if (lbl_80232F98 == 0)
        lbl_80232F98 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)obj + 0x38) = lbl_80232F98;
    fn_80056738(g, lbl_802095D0 + 0x24, lbl_802095D0 + 0x28, lbl_802095D0 + 0x2C, n);
}
