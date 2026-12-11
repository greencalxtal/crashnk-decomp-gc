//@ group: fn_1_14648C
//@ reference: fn_1_14648C
// 332 B, 5 copies. No dispatch: builds one 0x10-byte node, a second 0x10-byte
// node and a 0x18-byte node through the allocator vtable +0x1C, points the
// big node at the two small ones (+0x10/+0x14) and installs it at
// self->8->0x10. Each node's vtable is rewritten three times (base, middle,
// leaf); the second small node has only two vtable stores. Returns 1.
#include "rel/twins.h"

struct Eq14648CAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14648CNode {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq14648CSelf {
    Eq14648CAllocator* alloc;   // 0x00
    u8 pad4[4];
    Eq14648CNode* node;         // 0x08
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
}

extern "C" int ${name}(Eq14648CSelf* self) {
    Eq14648CAllocator* a0 = self->alloc;
    Eq14648CNode* n0 = self->node;
    Eq14648CNode* x = (Eq14648CNode*)a0->alloc(0x10);
    if (x != 0) {
        x->f0 = a0;
        x->f4 = &${s1};
        x->f8 = n0;
        x->fC = 0;
        x->f4 = &${s2};
        x->f4 = &${s3};
    }
    Eq14648CAllocator* a1 = self->alloc;
    Eq14648CNode* n1 = self->node;
    Eq14648CNode* y = (Eq14648CNode*)a1->alloc(0x10);
    if (y != 0) {
        y->f0 = a1;
        y->f4 = &${s1};
        y->f8 = n1;
        y->fC = 0;
        y->f4 = &${s4};
    }
    Eq14648CAllocator* a2 = self->alloc;
    Eq14648CNode* n2 = self->node;
    Eq14648CNode* z = (Eq14648CNode*)a2->alloc(0x18);
    if (z != 0) {
        z->f0 = a2;
        z->f4 = &${s1};
        z->f8 = n2;
        z->fC = 0;
        z->f4 = &${s2};
        z->f4 = &${s5};
        z->f10 = x;
        z->f14 = y;
    }
    self->node->f10 = z;
    return 1;
}
