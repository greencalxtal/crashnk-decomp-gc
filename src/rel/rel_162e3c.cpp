// REL unit .text 0x162E3C..0x163334: fn_1_162E3C builds a single
// 0x10-byte node (DD80 with 5 at +0xC when the word at
// self->8->8->0x34 is 0x12, else DD6C with 0) and returns 1.
// fn_1_162F48 is the mode 1/2 variant of the 161D54 dispatch: mode 1
// checks inner+0x17 and virtual slot 0x60 of inner+0x1C, stores slot
// 0x80 at inner+0x34 and builds one node, else builds the
// DCCC/DD6C pair under a 1C93C linker; mode 2 writes 3 to inner+0x4C
// and builds the DD44/DD44 pair; default gates on fn_1_145A60 and
// returns 6. Nodes come from the allocator at vtable+0x1C and are
// linked at self->8->0x10.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
#include "rel/twins.h"

struct Rel162E3CAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Rel162E3CNode {
    void* f0;   // 0x00 owner
    void* f4;   // 0x04 vtable
    void* f8;   // 0x08
    void* fC;   // 0x0C
    void* f10;  // 0x10
    void* f14;  // 0x14
};

struct Rel162E3CInnerObj {
    u8 pad0[4];
    void** vt;                      // 0x04 vtable pointer
};

struct Rel162E3CInner {
    u8 pad0[0x17];
    u8 f17;                         // 0x17
    u8 pad18[4];
    Rel162E3CInnerObj* f1C;         // 0x1C
    u8 pad20[0xC];
    void* f2C;                      // 0x2C
    void* f30;                      // 0x30
    void* f34;                      // 0x34
    u8 pad38[0x14];
    void* f4C;                      // 0x4C
};

struct Rel162E3CSelf {
    Rel162E3CAllocator* alloc;      // 0x00
    u8 pad4[4];
    Rel162E3CNode* node;            // 0x08
};

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1DD6C;
extern char lbl_1_data_1DCCC;
extern char lbl_1_data_1DD44;
extern char lbl_1_data_1DD80;
extern char lbl_1_data_1C93C;
extern u8 fn_1_145A60(Rel162E3CSelf* self);
}

typedef u8 (*Rel162E3CSlot60)(void*);
typedef void* (*Rel162E3CSlot80)(void*);

extern "C" int fn_1_162E3C(Rel162E3CSelf* self) {
    Rel162E3CNode* sink = self->node;
    Rel162E3CInner* inner = (Rel162E3CInner*)sink->f8;
#ifdef PORT
    if ((u32)inner->f34 == 0x12) {
#else
    if (*(u32*)inner->f34 == 0x12) {
#endif
        Rel162E3CAllocator* a = self->alloc;
        Rel162E3CNode* x = (Rel162E3CNode*)a->alloc(0x10);
        if (x != 0) {
            x->f0 = a;
            x->f4 = &lbl_1_data_1C858;
            x->f8 = sink;
            x->fC = (void*)5;
            x->f4 = &lbl_1_data_1C844;
            x->f4 = &lbl_1_data_1DD80;
        }
        self->node->f10 = x;
    } else {
        Rel162E3CAllocator* a = self->alloc;
        Rel162E3CNode* x = (Rel162E3CNode*)a->alloc(0x10);
        if (x != 0) {
            x->f0 = a;
            x->f4 = &lbl_1_data_1C858;
            x->f8 = sink;
            x->fC = 0;
            x->f4 = &lbl_1_data_1C844;
            x->f4 = &lbl_1_data_1DD6C;
        }
        self->node->f10 = x;
    }
    return 1;
}

extern "C" int fn_1_162F48(Rel162E3CSelf* self, int mode) {
    switch (mode) {
    case 1: {
        Rel162E3CInner* in = (Rel162E3CInner*)self->node->f8;
        if (in->f17 == 0) {
            if (((Rel162E3CSlot60)in->f1C->vt[0x18])(in->f1C) == 0) {
                Rel162E3CInnerObj* o = ((Rel162E3CInner*)self->node->f8)->f1C;
                ((Rel162E3CInner*)self->node->f8)->f34 =
                    ((Rel162E3CSlot80)o->vt[0x20])(o);
                Rel162E3CAllocator* a = self->alloc;
                Rel162E3CNode* n = self->node;
                Rel162E3CNode* x = (Rel162E3CNode*)a->alloc(0x10);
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
            Rel162E3CAllocator* a0 = self->alloc;
            Rel162E3CNode* n0 = self->node;
            Rel162E3CNode* x = (Rel162E3CNode*)a0->alloc(0x10);
            if (x != 0) {
                x->f0 = a0;
                x->f4 = &lbl_1_data_1C858;
                x->f8 = n0;
                x->fC = 0;
                x->f4 = &lbl_1_data_1C844;
                x->f4 = &lbl_1_data_1DCCC;
            }
            Rel162E3CAllocator* a1 = self->alloc;
            Rel162E3CNode* n1 = self->node;
            Rel162E3CNode* y = (Rel162E3CNode*)a1->alloc(0x10);
            if (y != 0) {
                y->f0 = a1;
                y->f4 = &lbl_1_data_1C858;
                y->f8 = n1;
                y->fC = 0;
                y->f4 = &lbl_1_data_1C844;
                y->f4 = &lbl_1_data_1DD6C;
            }
            Rel162E3CAllocator* a2 = self->alloc;
            Rel162E3CNode* n2 = self->node;
            Rel162E3CNode* z = (Rel162E3CNode*)a2->alloc(0x18);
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
    case 2: {
        ((Rel162E3CInner*)self->node->f8)->f4C = (void*)3;
        Rel162E3CAllocator* a0 = self->alloc;
        Rel162E3CNode* n0 = self->node;
        Rel162E3CNode* x = (Rel162E3CNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &lbl_1_data_1C858;
            x->f8 = n0;
            x->fC = 0;
            x->f4 = &lbl_1_data_1C844;
            x->f4 = &lbl_1_data_1DD44;
        }
        Rel162E3CAllocator* a1 = self->alloc;
        Rel162E3CNode* n1 = self->node;
        Rel162E3CNode* y = (Rel162E3CNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &lbl_1_data_1C858;
            y->f8 = n1;
            y->fC = 0;
            y->f4 = &lbl_1_data_1C844;
            y->f4 = &lbl_1_data_1DD44;
        }
        Rel162E3CAllocator* a2 = self->alloc;
        Rel162E3CNode* n2 = self->node;
        Rel162E3CNode* z = (Rel162E3CNode*)a2->alloc(0x18);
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
            Rel162E3CAllocator* a = self->alloc;
            Rel162E3CNode* n = self->node;
            Rel162E3CNode* x = (Rel162E3CNode*)a->alloc(0x10);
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
        return 6;
    }
    }
}
