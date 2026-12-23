// Engine unit .text 0x801414A4..0x801415C0 (fn_801414A4, 1 function): creates a temporary
// igObject (0x38 bytes), runs its class vtable chain, reads the field at the engine
// offset (lbl_802329D0->_390), releases the sub objects and deletes the instance.
#include "ig/ig_twins.h"

extern "C" char lbl_801F1534[];
extern "C" char lbl_8021EBDC[];
extern "C" char lbl_801F9E10[];
extern "C" void fn_80055B50(void* self);

// Release of an object with a count at +4 (object is freed when the masked count is 0).
static void releaseRef(void* p) {
    if (p == 0)
        return;
    igU32 rc = *(igU32*)((char*)p + 4) - 1;
    *(igU32*)((char*)p + 4) = rc;
    if ((rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// Release of a data pointer whose header {block, count} sits 8 bytes before it.
static void releaseBlock(void* data) {
    if (data == 0)
        return;
    igU32* h = (igU32*)((char*)data - 8);
    igU32 rc = h[1] - 1;
    h[1] = rc;
    if (rc == 0)
        fn_8006BD54((void*)h[0], h);
}

extern "C" void* fn_801414A4() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (obj) {
        fn_80055B50(obj);
        *(void**)obj = lbl_801F1534;
        *(igU32*)((char*)obj + 0x34) = 0;
        *(void**)obj = lbl_8021EBDC;
    }
    // shortcut: retail reads through a null obj here (garbage), this returns 0 instead.
    if (obj == 0)
        return 0;
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    *(void**)obj = lbl_8021EBDC;
    *(void**)obj = lbl_801F1534;
    releaseRef(*(void**)((char*)obj + 0x34));
    *(void**)obj = lbl_801F9E10;
    releaseBlock(*(void**)((char*)obj + 0xC));
    __dl__8igObjectFPv(obj);
    return result;
}
