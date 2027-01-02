// ig unit .text 0x80136394-0x80136450

#include "ig/ig_twins.h"

static inline void unref(void* p) {
    if (p)
        ((igObject*)p)->release();
}

// member release at obj+0x1C; retail tests the member's address as well
struct MemberAt1C {
    char pad[0x1C];
    void* member;
};
static inline void unrefAt1C(void* obj) {
    MemberAt1C* m = (MemberAt1C*)obj;
    if (&m->member)
        unref(m->member);
}

extern "C" char lbl_8021DCA8[];

extern "C" void* fn_80136394() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021DCA8;
        *(igU32*)(obj + 0x1C) = 0;
    }
    // retail reads through a null obj here, the allocator never fails
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_8021DCA8;
        unrefAt1C(obj);
        __dl__8igObjectFPv(obj);
    }
    return result;
}
