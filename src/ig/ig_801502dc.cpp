// Engine unit .text 0x801502DC..0x8015039C (1 function): registers the
// slot-table entries of the global meta object lbl_80242870 and stores the
// shared value in lbl_8023B010 (created once through fn_800575B0).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80242870;
extern char lbl_802210C8[];
extern void* lbl_8023B010;
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_801502DC() {
    void* g = lbl_80242870;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_802210C8 + 0x14, 1);
    void* obj = fn_80056674(g, n);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)obj + 0x38) = lbl_8023B010;
    fn_80056738(g, lbl_802210C8 + 0x28, lbl_802210C8 + 0x2C, lbl_802210C8 + 0x30, (void*)n);
}
