// ig unit .text 0x80133E10-0x8013413C

#include "ig/ig_twins.h"

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long s64;
typedef unsigned long long u64;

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

struct Sub {
    u8 pad00[8];
    s32 count;
    s32 capacity;
    void* items;
};
struct Obj {
    u8 pad00[0x38];
    Sub* sub38;
    u8 pad3C[0x58 - 0x3C];
    s32 f58;
    s32 f5C;
};

extern "C" char lbl_80217850[];
extern "C" char lbl_8021D328[];
extern "C" char lbl_8021D440[];

extern "C" void fn_80133E10(Obj* obj, s64 value) {
    *(s64*)&obj->f58 = value;
}

extern "C" void fn_80133E1C(Obj* obj) {
    if (*(s64*)&obj->f58 == -1) {
        Sub* sub = obj->sub38;
        s64* items = (s64*)sub->items;
        s64 delta = items[0] - items[sub->count - 1];
        obj->f58 = (s32)((u64)delta >> 32);
        obj->f5C = (s32)delta;
    }
}

extern "C" void* fn_80133F20(void* self, short flag);

extern "C" void* fn_80133E74() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x68, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80217850;
        *(void**)obj = lbl_8021D328;
        *(u32*)(obj + 0x08) = 0;
        *(u32*)(obj + 0x0C) = 0;
        *(u32*)(obj + 0x10) = 0;
        *(u32*)(obj + 0x14) = 0;
        *(void**)obj = lbl_8021D440;
        *(u32*)(obj + 0x38) = 0;
        *(u32*)(obj + 0x3C) = 0;
        *(u32*)(obj + 0x40) = 0;
        *(u32*)(obj + 0x44) = 0;
        *(u32*)(obj + 0x60) = 0;
    }
    // retail reads through a null obj here, the allocator never fails
    void* result = *(void**)(obj + lbl_802329D0->_390);
    fn_80133F20(obj, 1);
    return result;
}

extern "C" void* fn_80133F20(void* self, short flag) {
    if (self != 0) {
        *(void**)self = lbl_8021D440;
        unrefAt(self, 0x60);
        unrefAt(self, 0x44);
        unrefAt(self, 0x40);
        unrefAt(self, 0x3C);
        unrefAt(self, 0x38);
        if (self != 0) {
            *(void**)self = lbl_8021D328;
            unrefAt(self, 0x14);
            unrefAt(self, 0x10);
            unrefAt(self, 0x0C);
            unrefAt(self, 0x08);
        }
        if (flag > 0) {
            __dl__8igObjectFPv(self);
        }
    }
    return self;
}
