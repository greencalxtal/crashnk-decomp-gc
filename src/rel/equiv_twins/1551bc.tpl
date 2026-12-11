//@ group: fn_1_1551BC
//@ reference: fn_1_1551BC
// 1200 B, 2 copies. Same node-builder shape as the fn_1_14DFC0 family with
// the cases renumbered: 7 is the checked allocator chain (vtable +0x60 test,
// then the +0x80 call stored at +0x34), 4 and 5 the plain chains, and every
// other mode returns 5; case 5 writes 2 to +0x4C. Each case builds 0x10-byte
// nodes through the allocator vtable +0x1C and links them into a 0x18-byte
// node installed at self->8->0x10.
#include "rel/twins.h"

struct Eq1551BCAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq1551BCNode {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq1551BCInner2 {
    u8 pad0[8];
    u8 f8;      // 0x08
};

struct Eq1551BCSelf {
    Eq1551BCAllocator* alloc;   // 0x00
    u8 pad4[4];
    Eq1551BCNode* node;         // 0x08
};

struct Eq1551BCInner {
    u8 pad0[0x14];
    u8 f14;                     // 0x14
    u8 pad15[2];
    u8 f17;                     // 0x17
    void* f1C;                  // 0x1C
    u8 pad20[0x14];
    u32 f34;                    // 0x34
    u8 pad38[0x14];
    u32 f4C;                    // 0x4C
    u8 pad50[0x18];
    Eq1551BCInner2* f68;        // 0x68
};

struct Eq1551BCVt {
    void* slots[33];            // +0x60 is slot 24, +0x80 is slot 32
};

struct Eq1551BCVtObj {
    u32 pad0;                   // 0x00
    Eq1551BCVt* vt;             // 0x04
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

extern "C" int ${name}(Eq1551BCSelf* self, int mode) {
    switch (mode) {
    case 7: {
        Eq1551BCInner* inner = (Eq1551BCInner*)self->node->f8;
        Eq1551BCVtObj* o = (Eq1551BCVtObj*)inner->f1C;
        if (inner->f17 == 0 &&
            ((u32 (*)(Eq1551BCVtObj*))o->vt->slots[24])(o) == 0) {
            Eq1551BCVtObj* o2 = (Eq1551BCVtObj*)inner->f1C;
            inner->f34 = ((u32 (*)(Eq1551BCVtObj*))o2->vt->slots[32])(o2);
            Eq1551BCAllocator* a = self->alloc;
            Eq1551BCNode* n = self->node;
            Eq1551BCNode* x = (Eq1551BCNode*)a->alloc(0x10);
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
        Eq1551BCAllocator* a0 = self->alloc;
        Eq1551BCNode* n0 = self->node;
        Eq1551BCNode* x = (Eq1551BCNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s4};
        }
        Eq1551BCAllocator* a1 = self->alloc;
        Eq1551BCNode* n1 = self->node;
        Eq1551BCNode* y = (Eq1551BCNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s3};
        }
        Eq1551BCAllocator* a2 = self->alloc;
        Eq1551BCNode* n2 = self->node;
        Eq1551BCNode* z = (Eq1551BCNode*)a2->alloc(0x18);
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
        Eq1551BCAllocator* a0 = self->alloc;
        Eq1551BCNode* n0 = self->node;
        Eq1551BCNode* x = (Eq1551BCNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s6};
        }
        Eq1551BCAllocator* a1 = self->alloc;
        Eq1551BCNode* n1 = self->node;
        Eq1551BCNode* y = (Eq1551BCNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s3};
        }
        Eq1551BCAllocator* a2 = self->alloc;
        Eq1551BCNode* n2 = self->node;
        Eq1551BCNode* z = (Eq1551BCNode*)a2->alloc(0x18);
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
        Eq1551BCInner* inner = (Eq1551BCInner*)self->node->f8;
        inner->f4C = 2;
        Eq1551BCAllocator* a0 = self->alloc;
        Eq1551BCNode* n0 = self->node;
        Eq1551BCNode* x = (Eq1551BCNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s7};
        }
        Eq1551BCAllocator* a1 = self->alloc;
        Eq1551BCNode* n1 = self->node;
        Eq1551BCNode* y = (Eq1551BCNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s7};
        }
        Eq1551BCAllocator* a2 = self->alloc;
        Eq1551BCNode* n2 = self->node;
        Eq1551BCNode* z = (Eq1551BCNode*)a2->alloc(0x18);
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
        return 5;
    }
}
