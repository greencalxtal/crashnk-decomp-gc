// REL unit .text 0x14FF44..0x1503F4: mode dispatch on the second
// argument. Modes 4 and 5 build three-node chains (two 0x10-byte
// nodes then a 0x18-byte lbl_1_data_1C93C node linking them at
// +0x10/+0x14; 0 at every +0xC): mode 4 uses lbl_1_data_1D328 /
// lbl_1_data_1D460, mode 5 writes 2 to inner+0x4C and uses
// lbl_1_data_1D4AC for both. Mode 7 builds the lbl_1_data_1D5F8 /
// lbl_1_data_1D460 chain when the inner object's +0x17 byte is set or
// its +0x1C object's vtable +0x60 method returns a nonzero byte;
// otherwise it stores the +0x80 method result at inner+0x34 and
// builds the single lbl_1_data_1D460 node (1 at +0xC). Chains are
// installed at self->8->0x10 and 1 is returned; any other mode
// returns 0xA.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D328;
extern char lbl_1_data_1D460;
extern char lbl_1_data_1D4AC;
extern char lbl_1_data_1C93C;
extern char lbl_1_data_1D5F8;
}

struct Rel14FF44Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

struct Rel14FF44BigNode {
    void* owner;    // 0x00
    void* vt;       // 0x04
    void* f8;       // 0x08
    u32 fC;         // 0x0C
    void* f10;      // 0x10
    void* f14;      // 0x14
};

#define REL14FF44_NODE(dst, vt3, fc)                                                \
    do {                                                                             \
        TwinAllocator* a = *(TwinAllocator**)self;                                   \
        void* b = *(void**)((char*)self + 8);                                        \
        dst = (Rel14FF44Node*)a->alloc(0x10);                                        \
        if (dst != 0) {                                                              \
            dst->owner = a;                                                          \
            dst->vt = &lbl_1_data_1C858;                                             \
            dst->vt = &lbl_1_data_1C844;                                             \
            dst->vt = &(vt3);                                                        \
            dst->f8 = b;                                                             \
            dst->fC = (fc);                                                          \
        }                                                                            \
    } while (0)

#define REL14FF44_CHAIN(vta, vtb)                                                      \
    do {                                                                               \
        Rel14FF44Node* na; REL14FF44_NODE(na, vta, 0);                               \
        Rel14FF44Node* nb; REL14FF44_NODE(nb, vtb, 0);                               \
        TwinAllocator* a = *(TwinAllocator**)self;                                     \
        void* b = *(void**)((char*)self + 8);                                          \
        Rel14FF44BigNode* nc = (Rel14FF44BigNode*)a->alloc(0x18);                      \
        if (nc != 0) {                                                                 \
            nc->owner = a;                                                             \
            nc->vt = &lbl_1_data_1C858;                                                \
            nc->vt = &lbl_1_data_1C844;                                                \
            nc->vt = &lbl_1_data_1C93C;                                                \
            nc->f8 = b;                                                                \
            nc->fC = 0;                                                                \
            nc->f10 = na;                                                              \
            nc->f14 = nb;                                                              \
        }                                                                              \
        *(Rel14FF44BigNode**)((char*)*(void**)((char*)self + 8) + 0x10) = nc;         \
    } while (0)

extern "C" int fn_1_14FF44(void* self, int mode) {
    switch (mode) {
    case 7: {
        void* mid = *(void**)((char*)self + 8);
        void* inner = *(void**)((char*)mid + 8);
        int chain = 0;
        if (*(u8*)((char*)inner + 0x17) == 0) {
            void* obj = *(void**)((char*)inner + 0x1C);
            void** vt = *(void***)((char*)obj + 4);
            int r = ((int (*)(void*))vt[0x18])(obj);
            if ((u8)r == 0) {
                void* mid2 = *(void**)((char*)self + 8);
                void* inner2 = *(void**)((char*)mid2 + 8);
                void* obj2 = *(void**)((char*)inner2 + 0x1C);
                void** vt2 = *(void***)((char*)obj2 + 4);
                int r2 = ((int (*)(void*))vt2[0x20])(obj2);
                *(u32*)((char*)inner2 + 0x34) = (u32)r2;
                Rel14FF44Node* node; REL14FF44_NODE(node, lbl_1_data_1D460, 1);
                *(Rel14FF44Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
                return 1;
            }
        }
        REL14FF44_CHAIN(lbl_1_data_1D5F8, lbl_1_data_1D460);
        return 1;
    }
    case 4:
        REL14FF44_CHAIN(lbl_1_data_1D328, lbl_1_data_1D460);
        return 1;
    case 5: {
        void* mid = *(void**)((char*)self + 8);
        void* inner = *(void**)((char*)mid + 8);
        *(u32*)((char*)inner + 0x4C) = 2;
        REL14FF44_CHAIN(lbl_1_data_1D4AC, lbl_1_data_1D4AC);
        return 1;
    }
    default:
        return 0xA;
    }

}
