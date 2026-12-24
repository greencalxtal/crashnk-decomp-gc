// ig unit .text 0x80134B7C-0x80134DAC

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

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_80218990[];
extern "C" char lbl_8021D170[];
extern "C" void fn_800A66FC(void* p);

extern "C" void* fn_80134B7C() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x6C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(igU32*)(obj + 0x08) = 0;
        *(void**)obj = lbl_80219D14;
        *(igU32*)(obj + 0x0C) = 0;
        *(igU32*)(obj + 0x10) = 0;
        *(void**)obj = lbl_80218990;
        *(igU32*)(obj + 0x1C) = 0;
        *(void**)obj = lbl_8021D170;
        fn_800A66FC(obj + 0x20);
        *(igU32*)(obj + 0x64) = 0;
        *(igU32*)(obj + 0x68) = 0;
    }
    // retail reads through a null obj here, the allocator never fails
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_8021D170;
        unrefAt(obj, 0x68);
        unrefAt(obj, 0x64);
        if (obj) {
            *(void**)obj = lbl_80218990;
            unrefAt(obj, 0x1C);
            if (obj) {
                *(void**)obj = lbl_80219D14;
                unrefAt(obj, 0x10);
                unrefAt(obj, 0x0C);
                if (obj) {
                    *(void**)obj = __vt__13igNamedObject;
                    ((igStringRef*)(obj + 0x08))->~igStringRef();
                }
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
