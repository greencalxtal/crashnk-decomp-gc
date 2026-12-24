// ig unit .text 0x8013582C-0x801359A0

#include "ig/ig_twins.h"

static inline void unref(void* p) {
    if (p)
        ((igObject*)p)->release();
}

// member release; retail tests the member's address as well
static inline void unrefAt(void* obj, igU32 offset) {
    void** slot = (void**)((char*)obj + offset);
    if (slot)
        unref(*slot);
}

extern "C" char lbl_8021B118[];
extern "C" char lbl_80218C50[];

extern "C" void* fn_8013582C() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021B118;
        *(igU32*)(obj + 0x08) = 0;
        *(igU32*)(obj + 0x0C) = 0;
        *(igU32*)(obj + 0x10) = 0;
        *(igU32*)(obj + 0x14) = 0;
        *(void**)obj = lbl_80218C50;
    }
    // retail reads through a null obj here, the allocator never fails
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80218C50;
        if (obj) {
            *(void**)obj = lbl_8021B118;
            unrefAt(obj, 0x14);
            unrefAt(obj, 0x10);
            unrefAt(obj, 0x0C);
            unrefAt(obj, 0x08);
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
