//@ group: fn_1_14FE04
//@ reference: fn_1_14FE04
// 168 B, 2 copies. Clears the +0x4C word of the object reached through
// self->f8->f8, then asks self->f0 through vtable slot 0x1C with 0x10 for a new
// object. When one is returned it stores the owner at +0, three successive
// class-table pointers at +4 (the last one wins), the f8 owner at +8 and zero
// at +0xC, and finally publishes the result at self->f8+0x10.
#include "rel/twins.h"

struct Eq14FE04Obj {
    void* f0;      // 0x00
    void* f4;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

struct Eq14FE04Vt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* get(int n);   // vtable +0x1C
};

struct Eq14FE04Mid {
    u8 pad0[8];    // 0x00
    void* f8;      // 0x08
    u8 padC[4];    // 0x0C
    void* f10;     // 0x10
};

struct Eq14FE04Self {
    Eq14FE04Vt* f0;    // 0x00
    u8 pad4[4];        // 0x04
    Eq14FE04Mid* f8;   // 0x08
};

extern "C" {
extern u32 ${s1}[];
extern u32 ${s2}[];
extern u32 ${s3}[];
}

extern "C" void ${name}(Eq14FE04Self* self) {
    *(u32*)(*(u8**)((u8*)self->f8 + 8) + 0x4C) = 0;
    Eq14FE04Vt* x = self->f0;
    Eq14FE04Mid* y = self->f8;
    Eq14FE04Obj* r = (Eq14FE04Obj*)x->get(0x10);
    if (r) {
        r->f0 = x;
        r->f4 = (void*)${s1};
        r->f8 = y;
        r->fC = 0;
        r->f4 = (void*)${s2};
        r->f4 = (void*)${s3};
    }
    y->f10 = r;
}
