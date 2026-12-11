//@ group: fn_1_14EDC0
//@ reference: fn_1_156164
// 1276 B, 4 copies. State dispatch 1/4/5, default checks one flag through
// fn_1_145A60 and returns 0x20. Case 1 tests a byte at +0x17 and a vtable +0x60
// call on the +0x1C object of self->8->8; each case builds 0x10-byte nodes
// through the allocator at vtable+0x1C and links them into a 0x18-byte node
// installed at self->8->0x10. The node vtable is rewritten three times, as a
// base then two derived constructors would.
#include "rel/twins.h"

struct Eq14EDC0Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14EDC0Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq14EDC0Self {
    Eq14EDC0Allocator* alloc;   // 0x00
    u8 pad4[4];
    Eq14EDC0Node* node;         // 0x08
};

struct Eq14EDC0Inner {
    u8 pad0[0x17];
    u8 f17;                     // 0x17
    void* f1C;                  // 0x1C
    u8 pad20[0x2C];
    u32 f4C;                    // 0x4C
};

struct Eq14EDC0Vt {
    void* slots[25];            // +0x60 is slot 24
};

struct Eq14EDC0VtObj {
    u32 pad0;                   // 0x00
    Eq14EDC0Vt* vt;             // 0x04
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
extern "C" u32 ${s8}(Eq14EDC0Self* self);

extern "C" int ${name}(Eq14EDC0Self* self, int mode) {
    switch (mode) {
    case 1: {
        Eq14EDC0Inner* inner = (Eq14EDC0Inner*)self->node->f8;
        Eq14EDC0VtObj* o = (Eq14EDC0VtObj*)inner->f1C;
        if (inner->f17 == 0 &&
            ((u32 (*)(Eq14EDC0VtObj*))o->vt->slots[24])(o) == 0) {
            Eq14EDC0Allocator* a = self->alloc;
            Eq14EDC0Node* n = self->node;
            Eq14EDC0Node* x = (Eq14EDC0Node*)a->alloc(0x10);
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
        Eq14EDC0Allocator* a0 = self->alloc;
        Eq14EDC0Node* n0 = self->node;
        Eq14EDC0Node* x = (Eq14EDC0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s4};
        }
        Eq14EDC0Allocator* a1 = self->alloc;
        Eq14EDC0Node* n1 = self->node;
        Eq14EDC0Node* y = (Eq14EDC0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s4};
        }
        Eq14EDC0Allocator* a2 = self->alloc;
        Eq14EDC0Node* n2 = self->node;
        Eq14EDC0Node* z = (Eq14EDC0Node*)a2->alloc(0x18);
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
    case 4: {
        Eq14EDC0Allocator* a0 = self->alloc;
        Eq14EDC0Node* n0 = self->node;
        Eq14EDC0Node* x = (Eq14EDC0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s6};
        }
        Eq14EDC0Allocator* a1 = self->alloc;
        Eq14EDC0Node* n1 = self->node;
        Eq14EDC0Node* y = (Eq14EDC0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s3};
        }
        Eq14EDC0Allocator* a2 = self->alloc;
        Eq14EDC0Node* n2 = self->node;
        Eq14EDC0Node* z = (Eq14EDC0Node*)a2->alloc(0x18);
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
        Eq14EDC0Inner* inner = (Eq14EDC0Inner*)self->node->f8;
        inner->f4C = 9;
        Eq14EDC0Allocator* a0 = self->alloc;
        Eq14EDC0Node* n0 = self->node;
        Eq14EDC0Node* x = (Eq14EDC0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s7};
        }
        Eq14EDC0Allocator* a1 = self->alloc;
        Eq14EDC0Node* n1 = self->node;
        Eq14EDC0Node* y = (Eq14EDC0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s7};
        }
        Eq14EDC0Allocator* a2 = self->alloc;
        Eq14EDC0Node* n2 = self->node;
        Eq14EDC0Node* z = (Eq14EDC0Node*)a2->alloc(0x18);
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
            Eq14EDC0Allocator* a = self->alloc;
            Eq14EDC0Node* n = self->node;
            Eq14EDC0Node* x = (Eq14EDC0Node*)a->alloc(0x10);
            if (x != 0) {
                x->f0 = a;
                x->f4 = &${s1};
                x->f8 = n;
                x->fC = (void*)1;
                x->f4 = &${s2};
                x->f4 = &${s3};
            }
            self->node->f10 = x;
        }
        return 0x20;
    }
}
