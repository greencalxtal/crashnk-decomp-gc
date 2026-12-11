//@ group: fn_1_155B38
//@ reference: fn_1_155B38
// 292 B, 6 copies. Calls virtual slot 0x80 of inner+0x1C (vtable at +4) and
// allocates one 0x10-byte node from the vtable+0x1C allocator: vtable ${s3}
// when the call returns 0xA, else ${s4}. The node is linked at
// self->8->0x10 and the function returns 1.
#include "rel/twins.h"

struct Eq155B38Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq155B38Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
};

struct Eq155B38InnerObj {
    u8 pad0[4];
    void** vt;                      // 0x04
};

struct Eq155B38Inner {
    u8 pad0[0x1C];
    Eq155B38InnerObj* f1C;          // 0x1C
};

struct Eq155B38Self {
    Eq155B38Allocator* alloc;       // 0x00
    u8 pad4[4];
    Eq155B38Node* node;             // 0x08
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
}

typedef int (*Eq155B38Slot80)(void*);

extern "C" int ${name}(Eq155B38Self* self) {
    Eq155B38Inner* in = (Eq155B38Inner*)self->node->f8;
    Eq155B38Allocator* a = self->alloc;
    Eq155B38Node* n = self->node;
    if (((Eq155B38Slot80)in->f1C->vt[0x20])(in->f1C) == 0xA) {
        Eq155B38Node* x = (Eq155B38Node*)a->alloc(0x10);
        if (x != 0) {
            x->f0 = a;
            x->f4 = &${s1};
            x->f8 = n;
            x->fC = (void*)1;
            x->f4 = &${s2};
            x->f4 = &${s3};
        }
        self->node->f10 = x;
    } else {
        Eq155B38Node* y = (Eq155B38Node*)a->alloc(0x10);
        if (y != 0) {
            y->f0 = a;
            y->f4 = &${s1};
            y->f8 = n;
            y->fC = (void*)1;
            y->f4 = &${s2};
            y->f4 = &${s4};
        }
        self->node->f10 = y;
    }
    return 1;
}
