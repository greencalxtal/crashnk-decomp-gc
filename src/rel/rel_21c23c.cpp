// REL unit: fn_1_21C23C, instantiate of the vvEArc class (allocate, construct,
// read the class-size word, destroy).
#include "rel/vv_fire.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
void fn_1_F5C4C();
extern char lbl_1_data_31A2C[];
}

struct Arc_21c23c {
    void* vt;          // 0x00
    u8 pad4[0x10];
    u8 elems[0x2C];    // 0x14 (two 0x10-byte elements first)
    FRt* ref40;        // 0x40
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    Arc_21c23c() {
        __ct__8igObjectFv(this);
        vt = lbl_1_data_31A2C;
        fn_80007024(elems, (void*)fn_1_F5C4C, 0, 0x10, 2);
        ref40 = 0;
    }
    ~Arc_21c23c() {
        vt = lbl_1_data_31A2C;
        if ((char*)this + 0x40 != 0 && ref40) ref40->release();
    }
};

extern "C" s32 fn_1_21C23C() {
    Arc_21c23c* p = new Arc_21c23c;
    s32 r = *(s32*)((char*)p + *(s32*)((char*)lbl_802329D0 + 0x390));
    delete p;
    return r;
}
