// main_rel unit .text 0x14BC30-0x14BE48
// fn_1_14BC30: builds the 0x10/0x18-byte node chain under self->8 (M). Calls
// through vtables (vptr at obj+4, virtual slot at vtable+off; alloc = +0x1C).
#include "rel/twins.h"

struct Rel14BCNode {
    void* f0;    // 0x00 owner
    void* f4;    // 0x04 vtable
    void* f8;    // 0x08
    u32 fC;      // 0x0C
    void* f10;   // 0x10 (0x18-byte nodes only)
    void* f14;   // 0x14
};

struct Rel14BCObj {
    void* f0;
    void* f4;    // vptr
    u8 pad8[0x14];
    void* f1C;   // child with vtable (B)
    u8 pad20[0x18];
    u8 f38;      // flag cleared on the success path
};

struct Rel14BCMid {
    u8 pad0[8];
    Rel14BCObj* f8;  // A
    u32 fC;
    void* f10;       // result node
};

struct Rel14BCSelf {
    void* f0;        // allocator/owner
    u8 pad4[4];
    Rel14BCMid* f8;  // M
};

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1CBB4;
extern char lbl_1_data_1CBA0;
extern char lbl_1_data_1C93C;
}

static inline void* rel14bc_slot(const void* obj, u32 off) {
    return *(void**)((u8*)*(void**)((u8*)obj + 4) + off);
}

static inline void* rel14bc_alloc(void* owner, u32 size) {
    return ((void* (*)(void*, u32))*(void**)(*(u8**)owner + 0x1C))(owner, size);
}

extern "C" int fn_1_14BC30(Rel14BCSelf* self) {
    Rel14BCMid* m = self->f8;
    Rel14BCObj* a = m->f8;
    u32 tmp;
    ((void (*)(void*, void*, u32))rel14bc_slot(a, 0x6C))(a, &tmp, 0x21);
    void* b = a->f1C;
    u8 ok = ((u8 (*)(void*, void*, u32))rel14bc_slot(b, 0x34))(b, &tmp, 2);

    if (ok != 0) {
        a->f38 = 0;

        void* o = self->f0;
        Rel14BCNode* n1 = (Rel14BCNode*)rel14bc_alloc(o, 0x10);
        if (n1 != 0) {
            n1->f0 = o;
            n1->f4 = &lbl_1_data_1C858;
            n1->f8 = m;
            n1->fC = 0;
            n1->f4 = &lbl_1_data_1C844;
            n1->f4 = &lbl_1_data_1CBB4;
        }

        o = self->f0;
        Rel14BCNode* n2 = (Rel14BCNode*)rel14bc_alloc(o, 0x10);
        if (n2 != 0) {
            n2->f0 = o;
            n2->f4 = &lbl_1_data_1C858;
            n2->f8 = m;
            n2->fC = 0;
            n2->f4 = &lbl_1_data_1C844;
            n2->f4 = &lbl_1_data_1CBA0;
        }

        o = self->f0;
        Rel14BCNode* n3 = (Rel14BCNode*)rel14bc_alloc(o, 0x18);
        if (n3 != 0) {
            n3->f0 = o;
            n3->f4 = &lbl_1_data_1C858;
            n3->f8 = m;
            n3->fC = 0;
            n3->f4 = &lbl_1_data_1C844;
            n3->f4 = &lbl_1_data_1C93C;
            n3->f10 = n1;
            n3->f14 = n2;
        }
        m->f10 = n3;
    } else {
        void* o = self->f0;
        Rel14BCNode* n = (Rel14BCNode*)rel14bc_alloc(o, 0x10);
        if (n != 0) {
            n->f0 = o;
            n->f4 = &lbl_1_data_1C858;
            n->f8 = m;
            n->fC = 0;
            n->f4 = &lbl_1_data_1C844;
            n->f4 = &lbl_1_data_1CBA0;
        }
        m->f10 = n;
    }
    return 1;
}
