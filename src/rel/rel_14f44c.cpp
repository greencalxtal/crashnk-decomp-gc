// REL unit .text 0x14F44C..0x14F89C: mode dispatch on the second
// argument. Modes 4, 5 and 6 each build a three-node chain (two
// 0x10-byte nodes then a 0x18-byte lbl_1_data_1C93C node linking them
// at +0x10/+0x14; 0 at every +0xC): mode 4 uses lbl_1_data_1D328 /
// lbl_1_data_1D460, mode 6 uses lbl_1_data_1D4E8 / lbl_1_data_1D460,
// mode 5 uses lbl_1_data_1D3B0 / lbl_1_data_1D460. The chain is
// installed at self->8->0x10 and 1 is returned. Default: when
// fn_1_145A60(self) returns a nonzero byte, returns 0x16 without
// building; else builds the single lbl_1_data_1D460 node (1 at +0xC),
// installs it and returns 0x16.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D328;
extern char lbl_1_data_1D460;
extern char lbl_1_data_1D4E8;
extern char lbl_1_data_1C93C;
extern char lbl_1_data_1D3B0;
unsigned char fn_1_145A60(void* self);
}

struct Rel14F44CNode {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

struct Rel14F44CBigNode {
    void* owner;    // 0x00
    void* vt;       // 0x04
    void* f8;       // 0x08
    u32 fC;         // 0x0C
    void* f10;      // 0x10
    void* f14;      // 0x14
};

#define REL14F44C_NODE(dst, vt3, fc)                                                \
    do {                                                                             \
        TwinAllocator* a = *(TwinAllocator**)self;                                   \
        void* b = *(void**)((char*)self + 8);                                        \
        dst = (Rel14F44CNode*)a->alloc(0x10);                                        \
        if (dst != 0) {                                                              \
            dst->owner = a;                                                          \
            dst->vt = &lbl_1_data_1C858;                                             \
            dst->vt = &lbl_1_data_1C844;                                             \
            dst->vt = &(vt3);                                                        \
            dst->f8 = b;                                                             \
            dst->fC = (fc);                                                          \
        }                                                                            \
    } while (0)

#define REL14F44C_CHAIN(vta, vtb)                                                      \
    do {                                                                               \
        Rel14F44CNode* na; REL14F44C_NODE(na, vta, 0);                               \
        Rel14F44CNode* nb; REL14F44C_NODE(nb, vtb, 0);                               \
        TwinAllocator* a = *(TwinAllocator**)self;                                     \
        void* b = *(void**)((char*)self + 8);                                          \
        Rel14F44CBigNode* nc = (Rel14F44CBigNode*)a->alloc(0x18);                      \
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
        *(Rel14F44CBigNode**)((char*)*(void**)((char*)self + 8) + 0x10) = nc;         \
    } while (0)

extern "C" int fn_1_14F44C(void* self, int mode) {
    switch (mode) {
    case 4:
        REL14F44C_CHAIN(lbl_1_data_1D328, lbl_1_data_1D460);
        return 1;
    case 5:
        REL14F44C_CHAIN(lbl_1_data_1D3B0, lbl_1_data_1D460);
        return 1;
    case 6:
        REL14F44C_CHAIN(lbl_1_data_1D4E8, lbl_1_data_1D460);
        return 1;
    default:
        if ((u8)fn_1_145A60(self) != 0) {
            return 0x16;
        }
        {
            Rel14F44CNode* node; REL14F44C_NODE(node, lbl_1_data_1D460, 1);
            *(Rel14F44CNode**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        return 0x16;
    }
}
