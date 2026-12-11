//@ group: fn_1_14D088
//@ reference: fn_1_14D088
// 692 B, 4 copies. Mode switch 4/5. Both modes build 0x10-byte nodes through
// the allocator at vtable+0x1C and link them into a 0x18-byte node installed
// at self->8->0x10; mode 5 first sets +0x4C of self->8->8 and links its two
// 0x10-byte nodes in the other order. Default returns 0x10.
#include "rel/twins.h"

struct Eq14D088Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14D088Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq14D088Self {
    Eq14D088Allocator* alloc;   // 0x00
    u8 pad4[4];
    Eq14D088Node* node;         // 0x08
};

struct Eq14D088Inner {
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
}

extern "C" int ${name}(Eq14D088Self* self, int mode) {
    switch (mode) {
    case 4: {
        Eq14D088Allocator* a0 = self->alloc;
        Eq14D088Node* n0 = self->node;
        Eq14D088Node* x = (Eq14D088Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s3};
        }
        Eq14D088Allocator* a1 = self->alloc;
        Eq14D088Node* n1 = self->node;
        Eq14D088Node* y = (Eq14D088Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s4};
        }
        Eq14D088Allocator* a2 = self->alloc;
        Eq14D088Node* n2 = self->node;
        Eq14D088Node* z = (Eq14D088Node*)a2->alloc(0x18);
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
        ((Eq14D088Inner*)self->node->f8)->f4C = 1;
        Eq14D088Allocator* a0 = self->alloc;
        Eq14D088Node* n0 = self->node;
        Eq14D088Node* x = (Eq14D088Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s6};
        }
        Eq14D088Allocator* a1 = self->alloc;
        Eq14D088Node* n1 = self->node;
        Eq14D088Node* y = (Eq14D088Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s6};
        }
        Eq14D088Allocator* a2 = self->alloc;
        Eq14D088Node* n2 = self->node;
        Eq14D088Node* z = (Eq14D088Node*)a2->alloc(0x18);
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
        return 0x10;
    }
}
