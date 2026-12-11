//@ group: fn_1_155088
//@ reference: fn_1_155088
// 308 B, 3 copies. Two-node dispatch: mode 4 allocates one 0x10-byte node
// with a 1 at +0xC and installs it at self->8->0x10; mode 5 first writes 5 to
// +0x4C and builds the same node with another leaf vtable; every other mode
// returns 0xD. The node vtable is rewritten three times (base, middle, leaf).
#include "rel/twins.h"

struct Eq155088Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq155088Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
};

struct Eq155088Self {
    Eq155088Allocator* alloc;   // 0x00
    u8 pad4[4];
    Eq155088Node* node;         // 0x08
};

struct Eq155088Inner {
    u8 pad0[0x4C];
    u32 f4C;                    // 0x4C
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
}

extern "C" int ${name}(Eq155088Self* self, int mode) {
    switch (mode) {
    case 4: {
        Eq155088Allocator* a = self->alloc;
        Eq155088Node* n = self->node;
        Eq155088Node* x = (Eq155088Node*)a->alloc(0x10);
        if (x != 0) {
            x->f0 = a;
            x->f4 = &${s1};
            x->f8 = n;
            x->fC = (void*)1;
            x->f4 = &${s2};
            x->f4 = &${s3};
        }
        self->node->f10 = x;
        return 1;
    }
    case 5: {
        Eq155088Inner* inner = (Eq155088Inner*)self->node->f8;
        inner->f4C = 5;
        Eq155088Allocator* a = self->alloc;
        Eq155088Node* n = self->node;
        Eq155088Node* x = (Eq155088Node*)a->alloc(0x10);
        if (x != 0) {
            x->f0 = a;
            x->f4 = &${s1};
            x->f8 = n;
            x->fC = (void*)1;
            x->f4 = &${s2};
            x->f4 = &${s4};
        }
        self->node->f10 = x;
        return 1;
    }
    default:
        return 0xD;
    }
}
