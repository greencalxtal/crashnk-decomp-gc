//@ group: fn_1_145034
//@ reference: fn_1_145034
// 152 B, 4 copies. Builds a 0x10-byte node through the allocator vtable at
// self+0 (slot +0x1C), stores the allocator, three vtable words in a row (the
// last wins), the owner and 0xFF, installs it at +0xC, sets +0x4C to 1 and
// returns 1.
#include "rel/twins.h"

struct Eq145034Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq145034Node {
    void* owner;    // 0x00
    void* vt;       // 0x04
    void* f8;       // 0x08
    u32 fC;         // 0x0C
};

struct Eq145034Self {
    Eq145034Alloc* alloc;   // 0x00
    u8 pad4[8];
    Eq145034Node* node;     // 0x0C
    u8 pad10[0x3C];
    u32 f4C;                // 0x4C
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
}

extern "C" int ${name}(Eq145034Self* self) {
    self->f4C = 1;
    Eq145034Alloc* a = self->alloc;
    Eq145034Node* n = (Eq145034Node*)a->alloc(0x10);
    if (n != 0) {
        n->owner = a;
        n->vt = &${s1};
        n->f8 = self;
        n->fC = 0xFF;
        n->vt = &${s2};
        n->vt = &${s3};
    }
    self->node = n;
    return 1;
}
