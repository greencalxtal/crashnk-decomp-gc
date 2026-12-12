// REL unit .text 0x161D54..0x162140: mode dispatch of a node builder, the
// mode 4/5 variant of the fn_1_14D8A0 family (see equiv_161978). Mode 4
// checks a flag at inner+0x17 and virtual slot 0x60 of inner+0x1C, calls
// slot 0x80, stores its result at inner+0x34 and allocates one 0x10-byte
// node; otherwise (and in mode 5, after writing 4 to inner+0x4C) it builds
// two 0x10-byte nodes plus a 0x18-byte node holding both. Default calls
// fn_1_145A60 first and returns 0xF. Every node comes from the allocator
// at vtable+0x1C and is linked at self->8->0x10.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
#include "rel/twins.h"

struct Rel161D54Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Rel161D54Node {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Rel161D54InnerObj {
    u8 pad0[4];
    void** vt;                      // 0x04 vtable pointer
};

struct Rel161D54Inner {
    u8 pad0[0x17];
    u8 f17;                         // 0x17
    u8 pad18[4];
    Rel161D54InnerObj* f1C;         // 0x1C
    u8 pad20[0xC];
    void* f2C;                      // 0x2C
    void* f30;                      // 0x30
    void* f34;                      // 0x34
    u8 pad38[0x14];
    void* f4C;                      // 0x4C
};

struct Rel161D54Self {
    Rel161D54Allocator* alloc;      // 0x00
    u8 pad4[4];
    Rel161D54Node* node;            // 0x08
};

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1DD6C;
extern char lbl_1_data_1DC54;
extern char lbl_1_data_1DD44;
extern char lbl_1_data_1C93C;
extern u8 fn_1_145A60(Rel161D54Self* self);
}

typedef u8 (*Rel161D54Slot60)(void*);
typedef void* (*Rel161D54Slot80)(void*);

extern "C" int fn_1_161D54(Rel161D54Self* self, int mode) {
    switch (mode) {
    case 4: {
        Rel161D54Inner* in = (Rel161D54Inner*)self->node->f8;
        if (in->f17 == 0) {
            if (((Rel161D54Slot60)in->f1C->vt[0x18])(in->f1C) == 0) {
                Rel161D54InnerObj* o = ((Rel161D54Inner*)self->node->f8)->f1C;
                ((Rel161D54Inner*)self->node->f8)->f34 =
                    ((Rel161D54Slot80)o->vt[0x20])(o);
                Rel161D54Allocator* a = self->alloc;
                Rel161D54Node* n = self->node;
                Rel161D54Node* x = (Rel161D54Node*)a->alloc(0x10);
                if (x != 0) {
                    x->f0 = a;
                    x->f4 = &lbl_1_data_1C858;
                    x->f8 = n;
                    x->fC = (void*)1;
                    x->f4 = &lbl_1_data_1C844;
                    x->f4 = &lbl_1_data_1DD6C;
                }
                self->node->f10 = x;
                return 1;
            }
        }
        {
            Rel161D54Allocator* a0 = self->alloc;
            Rel161D54Node* n0 = self->node;
            Rel161D54Node* x = (Rel161D54Node*)a0->alloc(0x10);
            if (x != 0) {
                x->f0 = a0;
                x->f4 = &lbl_1_data_1C858;
                x->f8 = n0;
                x->fC = 0;
                x->f4 = &lbl_1_data_1C844;
                x->f4 = &lbl_1_data_1DC54;
            }
            Rel161D54Allocator* a1 = self->alloc;
            Rel161D54Node* n1 = self->node;
            Rel161D54Node* y = (Rel161D54Node*)a1->alloc(0x10);
            if (y != 0) {
                y->f0 = a1;
                y->f4 = &lbl_1_data_1C858;
                y->f8 = n1;
                y->fC = 0;
                y->f4 = &lbl_1_data_1C844;
                y->f4 = &lbl_1_data_1DD6C;
            }
            Rel161D54Allocator* a2 = self->alloc;
            Rel161D54Node* n2 = self->node;
            Rel161D54Node* z = (Rel161D54Node*)a2->alloc(0x18);
            if (z != 0) {
                z->f0 = a2;
                z->f4 = &lbl_1_data_1C858;
                z->f8 = n2;
                z->fC = 0;
                z->f4 = &lbl_1_data_1C844;
                z->f4 = &lbl_1_data_1C93C;
                z->f10 = x;
                z->f14 = y;
            }
            self->node->f10 = z;
            return 1;
        }
    }
    case 5: {
        ((Rel161D54Inner*)self->node->f8)->f4C = (void*)4;
        Rel161D54Allocator* a0 = self->alloc;
        Rel161D54Node* n0 = self->node;
        Rel161D54Node* x = (Rel161D54Node*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &lbl_1_data_1C858;
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &lbl_1_data_1C844;
            x->f4 = &lbl_1_data_1DD44;
        }
        Rel161D54Allocator* a1 = self->alloc;
        Rel161D54Node* n1 = self->node;
        Rel161D54Node* y = (Rel161D54Node*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &lbl_1_data_1C858;
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &lbl_1_data_1C844;
            y->f4 = &lbl_1_data_1DD44;
        }
        Rel161D54Allocator* a2 = self->alloc;
        Rel161D54Node* n2 = self->node;
        Rel161D54Node* z = (Rel161D54Node*)a2->alloc(0x18);
        if (z != 0) {
            z->f0 = a2;
            z->f4 = &lbl_1_data_1C858;
            z->f8 = n2;
            z->fC = 0;
            z->f4 = &lbl_1_data_1C844;
            z->f4 = &lbl_1_data_1C93C;
            z->f10 = x;
            z->f14 = y;
        }
        self->node->f10 = z;
        return 1;
    }
    default: {
        if (fn_1_145A60(self) == 0) {
            Rel161D54Allocator* a = self->alloc;
            Rel161D54Node* n = self->node;
            Rel161D54Node* x = (Rel161D54Node*)a->alloc(0x10);
            if (x != 0) {
                x->f0 = a;
                x->f4 = &lbl_1_data_1C858;
                x->f8 = n;
                x->fC = (void*)1;
                x->f4 = &lbl_1_data_1C844;
                x->f4 = &lbl_1_data_1DD6C;
            }
            self->node->f10 = x;
        }
        return 0xF;
    }
    }
}
