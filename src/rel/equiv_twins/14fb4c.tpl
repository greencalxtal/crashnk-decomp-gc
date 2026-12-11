//@ group: fn_1_14FB4C
//@ reference: fn_1_14FB4C
// 696 B, 3 copies. Event-node factory: reads the state at parent->8->0x34,
// dispatches 6..12 through the retail jump table (only the final vtable and a
// +0xC constant differ per case; 6/11/12 and the default share them), then
// allocates a 0x10-byte node through the allocator vtable +0x1C, stores the
// allocator, three vtable words in a row (the last wins), the parent and the
// constant, installs it at parent+0x10 and returns 1.
#include "rel/twins.h"

struct Eq14FB4CAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14FB4CNode {       // 0x14 bytes
    void* owner;            // 0x00
    void* vt;               // 0x04
    void* f8;               // 0x08
    void* fC;               // 0x0C
    void* f10;              // 0x10
};

struct Eq14FB4CSelf {
    Eq14FB4CAllocator* alloc;   // 0x00
    u8 pad4[4];
    Eq14FB4CNode* node;         // 0x08
};

struct Eq14FB4CInner {
    u8 pad0[0x34];
    u32 f34;                    // 0x34
};

extern "C" {
extern u32 ${s1}[];             // dispatch table: block addresses, never 0
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern char ${s6};
extern char ${s7};
extern char ${s8};
}

extern "C" int ${name}(Eq14FB4CSelf* self) {
    Eq14FB4CNode* parent = self->node;
    u32 idx = ((Eq14FB4CInner*)parent->f8)->f34 - 6;
    void* vt = &${s5};
    u32 mode = 0xD;
    if (idx <= 6 && ${s1}[idx] != 0) {   // the retail dispatch table
        switch (idx) {
        case 0:                         // state 6
        case 5:                         // state 11
        case 6:                         // state 12
            break;
        case 1:                         // state 7
            mode = 1; vt = &${s7}; break;
        case 2:                         // state 8
            mode = 1; vt = &${s6}; break;
        case 3:                         // state 9
            mode = 0; vt = &${s4}; break;
        case 4:                         // state 10
            mode = 1; vt = &${s8}; break;
        }
    }
    Eq14FB4CAllocator* a = self->alloc;
    Eq14FB4CNode* n = (Eq14FB4CNode*)a->alloc(0x10);
    if (n != 0) {
        n->owner = a;
        n->vt = &${s2};
        n->f8 = parent;
        n->fC = (void*)mode;
        n->vt = &${s3};
        n->vt = vt;
    }
    self->node->f10 = n;
    return 1;
}
