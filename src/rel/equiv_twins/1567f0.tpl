//@ group: fn_1_1567F0
//@ reference: fn_1_1567F0
// 1120 B, 2 copies. State dispatch 4/5/6 with the default checking one flag
// through a call and returning 0x16. Cases 4 and 6 build three 0x10-byte nodes
// through the allocator vtable +0x1C and link them into a 0x18-byte node
// installed at self->8->0x10; case 5 first writes 8 to +0x4C and uses the same
// vtable for both 0x10-byte nodes. The node vtable is rewritten three times
// (base, middle, leaf).
#include "rel/twins.h"

struct Eq1567F0Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq1567F0Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq1567F0Self {
    Eq1567F0Allocator* alloc;   // 0x00
    u8 pad4[4];
    Eq1567F0Node* node;         // 0x08
};

struct Eq1567F0Inner {
    u8 pad0[0x4C];
    u32 f4C;                    // 0x4C
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern char ${s6};
extern char ${s7};
}
extern "C" u32 ${s8}(Eq1567F0Self* self);

extern "C" int ${name}(Eq1567F0Self* self, int mode) {
    switch (mode) {
    case 4: {
        Eq1567F0Allocator* a0 = self->alloc;
        Eq1567F0Node* n0 = self->node;
        Eq1567F0Node* x = (Eq1567F0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s3};
        }
        Eq1567F0Allocator* a1 = self->alloc;
        Eq1567F0Node* n1 = self->node;
        Eq1567F0Node* y = (Eq1567F0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s4};
        }
        Eq1567F0Allocator* a2 = self->alloc;
        Eq1567F0Node* n2 = self->node;
        Eq1567F0Node* z = (Eq1567F0Node*)a2->alloc(0x18);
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
    case 6: {
        Eq1567F0Allocator* a0 = self->alloc;
        Eq1567F0Node* n0 = self->node;
        Eq1567F0Node* x = (Eq1567F0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s6};
        }
        Eq1567F0Allocator* a1 = self->alloc;
        Eq1567F0Node* n1 = self->node;
        Eq1567F0Node* y = (Eq1567F0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s4};
        }
        Eq1567F0Allocator* a2 = self->alloc;
        Eq1567F0Node* n2 = self->node;
        Eq1567F0Node* z = (Eq1567F0Node*)a2->alloc(0x18);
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
    case 5: {
        Eq1567F0Inner* inner = (Eq1567F0Inner*)self->node->f8;
        inner->f4C = 8;
        Eq1567F0Allocator* a0 = self->alloc;
        Eq1567F0Node* n0 = self->node;
        Eq1567F0Node* x = (Eq1567F0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s7};
        }
        Eq1567F0Allocator* a1 = self->alloc;
        Eq1567F0Node* n1 = self->node;
        Eq1567F0Node* y = (Eq1567F0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s7};
        }
        Eq1567F0Allocator* a2 = self->alloc;
        Eq1567F0Node* n2 = self->node;
        Eq1567F0Node* z = (Eq1567F0Node*)a2->alloc(0x18);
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
    default:
        if (${s8}(self) == 0) {
            Eq1567F0Allocator* a = self->alloc;
            Eq1567F0Node* n = self->node;
            Eq1567F0Node* x = (Eq1567F0Node*)a->alloc(0x10);
            if (x != 0) {
                x->f0 = a;
                x->f4 = &${s1};
                x->f8 = n;
                x->fC = (void*)1;
                x->f4 = &${s2};
                x->f4 = &${s4};
            }
            self->node->f10 = x;
        }
        return 0x16;
    }
}
