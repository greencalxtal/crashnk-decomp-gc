// Engine unit .text 0x80143578..0x801436A4 (fn_80143578, 1 function): creates a temporary
// igObject (0x28 bytes), sets its class vtable chain, reads the field at the engine offset
// (lbl_802329D0->_390), releases the two sub objects and deletes the instance.
#include "ig/ig_twins.h"

extern "C" char lbl_80220E40[];
extern "C" char lbl_8021EAD0[];
extern "C" char lbl_8021F010[];

// Release of an object with a count at +4 (object is freed when the masked count is 0).
static void releaseRef(void* p) {
    if (p == 0)
        return;
    igU32 rc = *(igU32*)((char*)p + 4) - 1;
    *(igU32*)((char*)p + 4) = rc;
    if ((rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

extern "C" void* fn_80143578() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x28, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80220E40;
        *(igU32*)((char*)obj + 8) = 0;
        *(void**)obj = lbl_8021EAD0;
        *(void**)obj = lbl_8021F010;
        *(igU32*)((char*)obj + 0x24) = 0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj == 0)
        return result;
    *(void**)obj = lbl_8021F010;
    releaseRef(*(void**)((char*)obj + 0x24));
    *(void**)obj = lbl_8021EAD0;
    *(void**)obj = lbl_80220E40;
    releaseRef(*(void**)((char*)obj + 8));
    __dl__8igObjectFPv(obj);
    return result;
}
