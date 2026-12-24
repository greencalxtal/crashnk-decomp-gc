// Engine unit .text 0x800DD2B8-0x800DD378 (fn_800DD2B8): registers the slot
// entries of the meta object lbl_8023AD38 and stores the shared value in
// lbl_8023AD98 (created once through fn_800575B0).
// Same shape as fn_801502DC, other table offsets.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023AD38;
extern void* lbl_8023AD98;
extern char lbl_80211548[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_800DD2B8() {
    void* g = lbl_8023AD38;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_80211548 + 0x20, 1);
    void* obj = fn_80056674(g, n);
    if (lbl_8023AD98 == 0)
        lbl_8023AD98 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)obj + 0x38) = lbl_8023AD98;
    fn_80056738(g, lbl_80211548 + 0x34, lbl_80211548 + 0x38, lbl_80211548 + 0x3C, (void*)n);
}
