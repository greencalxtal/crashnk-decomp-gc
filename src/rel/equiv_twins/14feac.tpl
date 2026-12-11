//@ group: fn_1_14FEAC
//@ reference: fn_1_14FEAC
// 152 B, 4 copies. Allocates a 0x10-byte node through the allocator at
// vtable+0x1C, fills it (owner, three vtable stores, constant 1), installs it
// at self->8->0x10 and returns 0x28.
#include "rel/twins.h"

struct Eq14FEACAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14FEACNode {
    void* f0;   // 0x00
    void* f4;   // 0x04
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
};

struct Eq14FEACSelf {
    Eq14FEACAllocator* alloc;   // 0x00
    u8 pad4[4];
    Eq14FEACNode* node;         // 0x08
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
}

extern "C" void* ${name}(Eq14FEACSelf* self) {
    Eq14FEACAllocator* a = self->alloc;
    Eq14FEACNode* b = self->node;
    Eq14FEACNode* n = (Eq14FEACNode*)a->alloc(0x10);
    if (n != 0) {
        n->f0 = a;
        n->f4 = &${s1};
        n->f8 = b;
        n->fC = (void*)1;
        n->f4 = &${s2};
        n->f4 = &${s3};
    }
    self->node->f10 = n;
    return (void*)0x09;
}
