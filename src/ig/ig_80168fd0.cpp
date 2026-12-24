// Engine unit .text 0x80168FD0..0x801690CC (fn_80168FD0): twin of fn_8016A4DC (ig_8016a4dc.cpp).

#include "ig/ig_twins.h"

extern "C" char lbl_80224CE8[];
extern "C" char lbl_80224C08[];

/* Drops one reference of p (count at +4, destroyed at zero). */
static void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_80168FD0() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80224CE8;
        *(void**)obj = lbl_80224C08;
        *(igU32*)((char*)obj + 0x8) = 0;
        *(igU32*)((char*)obj + 0xC) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80224C08;
        release_ref(*(void**)((char*)obj + 0xC));
        release_ref(*(void**)((char*)obj + 0x8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
