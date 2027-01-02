// ig unit .text 0x801210AC-0x8012119C
// fn_801210AC: twin of fn_80169398 (ig_80169398.cpp): default content of a 0x10-byte class.

#include "ig/ig_twins.h"

extern "C" char lbl_8021A3B8[];

struct IgSlots8 {
    char pad00[8];
    void* s08;
    void* s0C;
};

/* Drops one reference of p (count at +4, destroyed at zero). */
static void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

/* Member destructor shape: retail tests the slot address, then its value. */
static inline void release_slot(void** slot) {
    if (slot)
        release_ref(*slot);
}

extern "C" void* fn_801210AC() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021A3B8;
        *(igU32*)((char*)obj + 0x8) = 0;
        *(igU32*)((char*)obj + 0xC) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_8021A3B8;
        IgSlots8* o = (IgSlots8*)obj;
        if (&o->s0C)
            release_ref(o->s0C);
        if (&o->s08)
            release_ref(o->s08);
        __dl__8igObjectFPv(obj);
    }
    return result;
}
