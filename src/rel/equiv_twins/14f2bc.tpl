//@ group: fn_1_14F2BC
//@ reference: fn_1_14F2BC
// 400 B, 3 copies. Mode dispatcher: mode 1 resets the OS and returns 1;
// mode 2 builds three 0x10/0x10/0x18-byte nodes through the allocator vtable
// at self+0 slot +0x1C, each storing the allocator, three vtable words in a
// row (the last wins), the allocator's +8 value and 0, and the third node
// linking the first two at +0x10/+0x14; the third is installed at
// self->f8+0x10 and 1 is returned. Any other mode returns 0x29.
#include "rel/twins.h"

struct Eq14F2BCAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14F2BCNode {
    void* owner;    // 0x00
    void* vt;       // 0x04
    void* f8;       // 0x08
    void* fC;       // 0x0C
    void* f10;      // 0x10
    void* f14;      // 0x14
};

struct Eq14F2BCTarget {
    u8 pad0[0x10];
    void* f10;      // 0x10
};

struct Eq14F2BCSelf {
    Eq14F2BCAlloc* alloc;   // 0x00
    u8 pad4[4];
    Eq14F2BCTarget* f8;     // 0x08
};

extern "C" {
void OSResetSystem(int reset, int mask, int force);
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
}

extern "C" int ${name}(Eq14F2BCSelf* self, int mode) {
    switch (mode) {
    case 1:
        OSResetSystem(1, 0, 1);
        return 1;
    case 2: {
        Eq14F2BCAlloc* a = self->alloc;
        void* p = self->f8;
        Eq14F2BCNode* n1 = (Eq14F2BCNode*)a->alloc(0x10);
        if (n1 != 0) {
            n1->owner = a;
            n1->vt = &${s1};
            n1->f8 = p;
            n1->fC = 0;
            n1->vt = &${s2};
            n1->vt = &${s3};
        }
        a = self->alloc;
        p = self->f8;
        Eq14F2BCNode* n2 = (Eq14F2BCNode*)a->alloc(0x10);
        if (n2 != 0) {
            n2->owner = a;
            n2->vt = &${s1};
            n2->f8 = p;
            n2->fC = 0;
            n2->vt = &${s2};
            n2->vt = &${s4};
        }
        a = self->alloc;
        p = self->f8;
        Eq14F2BCNode* n3 = (Eq14F2BCNode*)a->alloc(0x18);
        if (n3 != 0) {
            n3->owner = a;
            n3->vt = &${s1};
            n3->f8 = p;
            n3->fC = 0;
            n3->vt = &${s2};
            n3->vt = &${s5};
            n3->f10 = n1;
            n3->f14 = n2;
        }
        self->f8->f10 = n3;
        return 1;
    }
    default:
        return 0x29;
    }
}
