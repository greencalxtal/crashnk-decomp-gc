// REL unit .text 0x21C4E4..0x21C85C: vvEArc field registration, instantiate of
// the vvEArcVertexPool-derived class and its destructor.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_8003A1D4(FField* field, float v);
void fn_80045A94(FField* field, int v);
void* fn_1_21C85C(void* self, short flags);
extern char lbl_1_data_31308[];
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_31E18[];
extern char lbl_1_data_31D84[];
extern float lbl_1_rodata_17888;
extern FRt* lbl_1_bss_5E4AC[];
extern u32 lbl_1_bss_5E568;
}

// Meta field with a word at 0x34 (set to 2 below) and a byte flag there.
struct ArcField {
    u8 pad0[0x34];
    union {
        u8 flag;
        u32 word;
    } u34;
    u32 f38;
};

struct ArcPool_21c4e4 {
    void* vt;      // 0x00
    u32 pad4;
    FRt* r8;       // 0x08
    FRt* rC;
    FRt* r10;
    u32 pad14[2];
    FRt* r1C;
    FRt* r20;
    u32 pad24;
    FRt* r28;
    u8 pad2C[0x58 - 0x2C];
    FRt* r58;      // 0x58
    FRt* r5C;
    FRt* r60;
    FRt* r64;
    FRt* r68;
    FRt* r6C;      // 0x6C
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    ArcPool_21c4e4() {
        __ct__8igObjectFv(this);
        vt = lbl_1_data_1E2F8;
        r8 = 0;
        vt = lbl_80219D14;
        rC = 0;
        r10 = 0;
        vt = lbl_80218990;
        r1C = 0;
        vt = lbl_802155B8;
        r20 = 0;
        vt = lbl_80218628;
        r28 = 0;
        vt = lbl_1_data_31E18;
        vt = lbl_1_data_31D84;
        r58 = 0;
        r5C = 0;
        r60 = 0;
        r64 = 0;
        r68 = 0;
        r6C = 0;
    }
};

#pragma opt_propagation off
extern "C" void fn_1_21C4E4() {
    char* str = lbl_1_data_31308;
    FRt* m = lbl_1_bss_5E4AC[0];
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x24, 8);
    fn_8003A1D4((FField*)fn_80056674(m, idx), lbl_1_rodata_17888);
    fn_80045A94((FField*)fn_80056674(m, idx + 2), 1);
    ((ArcField*)fn_80056674(m, idx + 3))->u34.word = 2;
    ArcField* f = (ArcField*)fn_80056674(m, idx + 7);
    if (lbl_1_bss_5E568 == 0) lbl_1_bss_5E568 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_5E568;
    f->u34.flag = 1;
    fn_80056738(m, str + 0xAC, str + 0xCC, str + 0xEC, idx);
}
#pragma opt_propagation reset

struct ArcPool_21c4e4;
extern "C" void* fn_1_21C6D8(ArcPool_21c4e4* self, short flags);

extern "C" s32 fn_1_21C5F0() {
    ArcPool_21c4e4* p = new ArcPool_21c4e4;
    s32 r = *(s32*)((char*)p + *(s32*)((char*)lbl_802329D0 + 0x390));
    fn_1_21C6D8(p, 1);
    return r;
}

static inline void drop(FRt* r) {
    if (r) r->release();
}

extern "C" void* fn_1_21C6D8(ArcPool_21c4e4* self, short flags) {
    if (self != 0) {
        self->vt = lbl_1_data_31D84;
        if ((char*)self + 0x6C != 0) drop(self->r6C);
        if ((char*)self + 0x68 != 0) drop(self->r68);
        if ((char*)self + 0x64 != 0) drop(self->r64);
        if ((char*)self + 0x60 != 0) drop(self->r60);
        if ((char*)self + 0x5C != 0) drop(self->r5C);
        if ((char*)self + 0x58 != 0) drop(self->r58);
        fn_1_21C85C(self, 0);
        if (flags > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
