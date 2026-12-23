// Equivalent: fn_1_1492AC. Sibling of fn_1_148F74: two ways into building the
// three-node group installed at mid->0x10.
#include "rel/twins.h"

struct Eq1492ACAllocator {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq1492ACObj {
    u32 f0;                          // 0x00, vtable at 0x04
    virtual void d0();
    virtual u8 vC(u32 a, u32 b);     // vtable +0x0C
    virtual u8 v10();                // vtable +0x10
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual u8 vB4();                // vtable +0xB4
};

struct Eq1492ACInner {
    u8 pad0[0x1C];
    Eq1492ACObj* f1C;
    u8 pad20[0xC];
    u32 f2C;                         // 0x2C
    u32 f30;                         // 0x30
    u32 f34;                         // 0x34
};

struct Eq1492ACNode;

struct Eq1492ACMid {
    u32 f0;
    u32 f4;
    Eq1492ACInner* f8;                  // 0x08
    u32 fC;
    Eq1492ACNode* f10;                  // 0x10
};

struct Eq1492ACNode {
    void* f0;                        // owner
    void* f4;                        // vtable
    void* f8;
    u32 fC;
    void* f10;
    void* f14;
};

struct Eq1492ACSelf {
    Eq1492ACAllocator* alloc;           // 0x00
    u32 f4;
    Eq1492ACMid* mid;                   // 0x08
};

extern "C" {
extern void fn_1_14582C(void* self, u32 arg);
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1C914;
extern char lbl_1_data_1C928;
extern char lbl_1_data_1C93C;
extern char lbl_1_data_1CAAC;
}

extern "C" int fn_1_1492AC(Eq1492ACSelf* self) {
    Eq1492ACInner* in = self->mid->f8;
    u32 state = in->f34;
    if (state != 0 && state != 6) {
        fn_1_14582C(self, state);
        return 1;
    }
    if (in->f1C->vB4()) {
        self->mid->f8->f1C->v10();
        Eq1492ACAllocator* a0 = self->alloc;
        Eq1492ACMid* m0 = self->mid;
        Eq1492ACNode* x = (Eq1492ACNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &lbl_1_data_1C858;
            x->f8 = m0;
            x->fC = 0;
            x->f4 = &lbl_1_data_1C844;
            x->f4 = &lbl_1_data_1CAAC;
        }
        Eq1492ACAllocator* a1 = self->alloc;
        Eq1492ACMid* m1 = self->mid;
        Eq1492ACNode* y = (Eq1492ACNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &lbl_1_data_1C858;
            y->f8 = m1;
            y->fC = 0;
            y->f4 = &lbl_1_data_1C844;
            y->f4 = &lbl_1_data_1CAAC;
        }
        Eq1492ACAllocator* a2 = self->alloc;
        Eq1492ACMid* m2 = self->mid;
        Eq1492ACNode* z = (Eq1492ACNode*)a2->alloc(0x18);
        if (z != 0) {
            z->f0 = a2;
            z->f4 = &lbl_1_data_1C858;
            z->f8 = m2;
            z->fC = 0;
            z->f4 = &lbl_1_data_1C844;
            z->f4 = &lbl_1_data_1C93C;
            z->f10 = x;
            z->f14 = y;
        }
        self->mid->f10 = z;
        return 1;
    }
    Eq1492ACInner* cur = self->mid->f8;
    if (cur->f1C->vC(cur->f2C, cur->f30)) {
        Eq1492ACAllocator* a0 = self->alloc;
        Eq1492ACMid* m0 = self->mid;
        Eq1492ACNode* x = (Eq1492ACNode*)a0->alloc(0x10);
        if (x != 0) {
            x->f0 = a0;
            x->f4 = &lbl_1_data_1C858;
            x->f8 = m0;
            x->fC = 0;
            x->f4 = &lbl_1_data_1C928;
        }
        Eq1492ACAllocator* a1 = self->alloc;
        Eq1492ACMid* m1 = self->mid;
        Eq1492ACNode* y = (Eq1492ACNode*)a1->alloc(0x10);
        if (y != 0) {
            y->f0 = a1;
            y->f4 = &lbl_1_data_1C858;
            y->f8 = m1;
            y->fC = 0;
            y->f4 = &lbl_1_data_1C914;
        }
        Eq1492ACAllocator* a2 = self->alloc;
        Eq1492ACMid* m2 = self->mid;
        Eq1492ACNode* z = (Eq1492ACNode*)a2->alloc(0x18);
        if (z != 0) {
            z->f0 = a2;
            z->f4 = &lbl_1_data_1C858;
            z->f8 = m2;
            z->fC = 0;
            z->f4 = &lbl_1_data_1C844;
            z->f4 = &lbl_1_data_1C93C;
            z->f10 = x;
            z->f14 = y;
        }
        self->mid->f10 = z;
    } else {
        fn_1_14582C(self, 0);
    }
    return 1;
}
