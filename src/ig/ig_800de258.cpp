// Engine unit .text 0x800DE258-0x800DE390 (fn_800DE258): registers the slot
// entries of the meta object lbl_8023AD98 (flag byte at +0x34, shared values
// from lbl_80233838, lbl_8023AD68 and lbl_802337FC, flag byte at +0x26).
// Same shape as fn_801502DC.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023AD98;
extern void* lbl_80233838;
extern void* lbl_8023AD68;
extern void* lbl_802337FC;
extern char lbl_80211BF0[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_800DE258() {
    void* g = lbl_8023AD98;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_80211BF0 + 0x1C, 3);
    void* o = fn_80056674(g, n);
    if (lbl_80233838 == 0)
        lbl_80233838 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)o + 0x38) = lbl_80233838;
    *(igU8*)((char*)o + 0x34) = 1;
    o = fn_80056674(g, n + 1);
    if (lbl_8023AD68 == 0)
        lbl_8023AD68 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)o + 0x38) = lbl_8023AD68;
    o = fn_80056674(g, n + 2);
    *(void**)((char*)o + 0x38) = lbl_802337FC;
    *(igU8*)((char*)o + 0x26) = 0;
    fn_80056738(g, lbl_80211BF0 + 0x54, lbl_80211BF0 + 0x60, lbl_80211BF0 + 0x6C, (void*)n);
}
