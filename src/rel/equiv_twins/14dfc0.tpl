//@ group: fn_1_14DFC0
//@ reference: fn_1_14DFC0
// 1360 B, 2 copies. State dispatch 1/4/5 like the fn_1_14EDC0 family, with
// three differences traced from the asm: case 1 first calls vtable +0x80 on
// the +0x1C object and stores the result at +0x34, case 5 writes 6 to +0x4C,
// and the default path returns 0x18 when +0x14 is set and +0x68 has a set
// byte at +8, 0x17 otherwise (it no longer returns 0x20). Each case builds
// 0x10-byte nodes through the allocator vtable +0x1C and links them into a
// 0x18-byte node installed at self->8->0x10.
#include "rel/twins.h"

struct Eq14DFC0Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14DFC0Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq14DFC0Inner2 {
    u8 pad0[8];
    u8 f8;      // 0x08
};

struct Eq14DFC0Self {
    Eq14DFC0Allocator* alloc;   // 0x00
    u8 pad4[4];
    Eq14DFC0Node* node;         // 0x08
};

struct Eq14DFC0Inner {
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
    Eq14DFC0Inner2* f68;        // 0x68
};

struct Eq14DFC0Vt {
    void* slots[33];            // +0x60 is slot 24, +0x80 is slot 32
};

struct Eq14DFC0VtObj {
    u32 pad0;                   // 0x00
    Eq14DFC0Vt* vt;             // 0x04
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
extern "C" u32 ${s8}(Eq14DFC0Self* self);

extern "C" int ${name}(Eq14DFC0Self* self, int mode) {
    switch (mode) {
    case 1: {
        Eq14DFC0Inner* inner = (Eq14DFC0Inner*)self->node->f8;
        Eq14DFC0VtObj* o = (Eq14DFC0VtObj*)inner->f1C;
        if (inner->f17 == 0 &&
            ((u32 (*)(Eq14DFC0VtObj*))o->vt->slots[24])(o) == 0) {
            Eq14DFC0VtObj* o2 = (Eq14DFC0VtObj*)inner->f1C;
            inner->f34 = ((u32 (*)(Eq14DFC0VtObj*))o2->vt->slots[32])(o2);
            Eq14DFC0Allocator* a = self->alloc;
            Eq14DFC0Node* n = self->node;
            Eq14DFC0Node* x = (Eq14DFC0Node*)a->alloc(0x10);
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
        Eq14DFC0Allocator* a0 = self->alloc;
        Eq14DFC0Node* n0 = self->node;
        Eq14DFC0Node* x = (Eq14DFC0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s4};
        }
        Eq14DFC0Allocator* a1 = self->alloc;
        Eq14DFC0Node* n1 = self->node;
        Eq14DFC0Node* y = (Eq14DFC0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s3};
        }
        Eq14DFC0Allocator* a2 = self->alloc;
        Eq14DFC0Node* n2 = self->node;
        Eq14DFC0Node* z = (Eq14DFC0Node*)a2->alloc(0x18);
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
        Eq14DFC0Allocator* a0 = self->alloc;
        Eq14DFC0Node* n0 = self->node;
        Eq14DFC0Node* x = (Eq14DFC0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s6};
        }
        Eq14DFC0Allocator* a1 = self->alloc;
        Eq14DFC0Node* n1 = self->node;
        Eq14DFC0Node* y = (Eq14DFC0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s3};
        }
        Eq14DFC0Allocator* a2 = self->alloc;
        Eq14DFC0Node* n2 = self->node;
        Eq14DFC0Node* z = (Eq14DFC0Node*)a2->alloc(0x18);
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
        Eq14DFC0Inner* inner = (Eq14DFC0Inner*)self->node->f8;
        inner->f4C = 6;
        Eq14DFC0Allocator* a0 = self->alloc;
        Eq14DFC0Node* n0 = self->node;
        Eq14DFC0Node* x = (Eq14DFC0Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s7};
        }
        Eq14DFC0Allocator* a1 = self->alloc;
        Eq14DFC0Node* n1 = self->node;
        Eq14DFC0Node* y = (Eq14DFC0Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s7};
        }
        Eq14DFC0Allocator* a2 = self->alloc;
        Eq14DFC0Node* n2 = self->node;
        Eq14DFC0Node* z = (Eq14DFC0Node*)a2->alloc(0x18);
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
            Eq14DFC0Allocator* a = self->alloc;
            Eq14DFC0Node* n = self->node;
            Eq14DFC0Node* x = (Eq14DFC0Node*)a->alloc(0x10);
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
        {
            Eq14DFC0Inner* inner = (Eq14DFC0Inner*)self->node->f8;
            if (inner->f14 != 0 && inner->f68->f8 != 0) return 0x18;
        }
        return 0x17;
    }
}
