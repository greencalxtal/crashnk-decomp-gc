//@ group: fn_1_14E9DC
//@ reference: fn_1_155C5C
// 996 B, 4 copies. Mode switch 1/2/default over a node builder. Mode 1 checks
// a flag at inner+0x17 and a virtual slot 0xC of inner+0x1C, calls slot 0x80,
// stores its result at inner+0x34 and allocates one 0x10-byte node; otherwise
// (and in mode 2) it builds two 0x10-byte nodes plus a 0x18-byte node holding
// both. Default calls fn_1_145A60 first and returns 0x21. Every node comes
// from the allocator at vtable+0x1C and is linked at self->8->0x10.
#include "rel/twins.h"

struct Eq14E9DCAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14E9DCNode {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Eq14E9DCInnerObj {
    u8 pad0[4];
    void** vt;                      // 0x04 vtable pointer
};

struct Eq14E9DCInner {
    u8 pad0[0x17];
    u8 f17;                         // 0x17
    u8 pad18[4];
    Eq14E9DCInnerObj* f1C;          // 0x1C
    u8 pad20[0xC];
    void* f2C;                      // 0x2C
    void* f30;                      // 0x30
    void* f34;                      // 0x34
};

struct Eq14E9DCSelf {
    Eq14E9DCAllocator* alloc;       // 0x00
    u8 pad4[4];
    Eq14E9DCNode* node;             // 0x08
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern char ${s6};
extern u8 ${s7}(Eq14E9DCSelf* self);
}

typedef u8 (*Eq14E9DCSlotC)(void*, void*, void*);
typedef void* (*Eq14E9DCSlot80)(void*);

extern "C" int ${name}(Eq14E9DCSelf* self, int mode) {
    switch (mode) {
    case 1: {
        Eq14E9DCInner* in = (Eq14E9DCInner*)self->node->f8;
        if (in->f17 == 0) {
            if (((Eq14E9DCSlotC)in->f1C->vt[3])(in->f1C, in->f2C, in->f30) == 0) {
                Eq14E9DCInnerObj* o = ((Eq14E9DCInner*)self->node->f8)->f1C;
                ((Eq14E9DCInner*)self->node->f8)->f34 =
                    ((Eq14E9DCSlot80)o->vt[0x20])(o);
                Eq14E9DCAllocator* a = self->alloc;
                Eq14E9DCNode* n = self->node;
                Eq14E9DCNode* x = (Eq14E9DCNode*)a->alloc(0x10);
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
        }
        {
            Eq14E9DCAllocator* a0 = self->alloc;
            Eq14E9DCNode* n0 = self->node;
            Eq14E9DCNode* x = (Eq14E9DCNode*)a0->alloc(0x10);
            if (x != 0) {
                x->f0 = a0;
                x->f4 = &${s1};
                x->f8 = n0;
                x->fC = 0;
                x->f4 = &${s2};
                x->f4 = &${s4};
            }
            Eq14E9DCAllocator* a1 = self->alloc;
            Eq14E9DCNode* n1 = self->node;
            Eq14E9DCNode* y = (Eq14E9DCNode*)a1->alloc(0x10);
            if (y != 0) {
                y->f0 = a1;
                y->f4 = &${s1};
                y->f8 = n1;
                y->fC = 0;
                y->f4 = &${s2};
                y->f4 = &${s4};
            }
            Eq14E9DCAllocator* a2 = self->alloc;
            Eq14E9DCNode* n2 = self->node;
            Eq14E9DCNode* z = (Eq14E9DCNode*)a2->alloc(0x18);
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
    }
    case 2: {
        Eq14E9DCAllocator* a0 = self->alloc;
        Eq14E9DCNode* n0 = self->node;
        Eq14E9DCNode* x = (Eq14E9DCNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &${s1};
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &${s2};
            x->f4 = &${s6};
        }
        Eq14E9DCAllocator* a1 = self->alloc;
        Eq14E9DCNode* n1 = self->node;
        Eq14E9DCNode* y = (Eq14E9DCNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &${s1};
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &${s2};
            y->f4 = &${s3};
        }
        Eq14E9DCAllocator* a2 = self->alloc;
        Eq14E9DCNode* n2 = self->node;
        Eq14E9DCNode* z = (Eq14E9DCNode*)a2->alloc(0x18);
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
    default: {
        if (${s7}(self) != 0) {
            return 0x21;
        }
        Eq14E9DCAllocator* a = self->alloc;
        Eq14E9DCNode* n = self->node;
        Eq14E9DCNode* x = (Eq14E9DCNode*)a->alloc(0x10);
        if (x != 0) {
            x->f0 = a;
            x->f4 = &${s1};
            x->f8 = n;
            x->fC = (void*)1;
            x->f4 = &${s2};
            x->f4 = &${s3};
        }
        self->node->f10 = x;
        return 0x21;
    }
    }
}
