// Engine unit .text 0x80144668..0x801447DC (fn_80144668, 1 function): a 0x24-byte
// temporary instance (two vtables, four reference slots) whose slot named by the
// engine globals (+0x390) is returned, then destroyed.
#include "ig/ig_twins.h"

extern "C" char lbl_8021FB28[];
extern "C" char lbl_8021F2F0[];

static void ig_unref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_80144668() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021FB28;
        *(igU32*)(obj + 0x0C) = 0;
        *(igU32*)(obj + 0x10) = 0;
        *(igU32*)(obj + 0x14) = 0;
        *(igU32*)(obj + 0x1C) = 0;
        *(void**)obj = lbl_8021F2F0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (!obj) return result;
    *(void**)obj = lbl_8021F2F0;
    *(void**)obj = lbl_8021FB28;
    ig_unref(*(void**)(obj + 0x1C));
    ig_unref(*(void**)(obj + 0x14));
    ig_unref(*(void**)(obj + 0x10));
    ig_unref(*(void**)(obj + 0x0C));
    __dl__8igObjectFPv(obj);
    return result;
}
