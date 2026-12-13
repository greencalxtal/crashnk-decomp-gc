// REL unit .text 0x1F71E8..0x1F752C: instantiate (fn_1_1F71E8, 0x58-byte
// object) and its destructor fn_1_1F72B8 in the same TU. Verified
// against the retail disassembly; shapes as in rel_1dac78.cpp and
// rel_1e5be8.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation,
// stores, releases and the fn_1_19FE2C string release; GC/2.7 lays out
// the nested destructor checks differently.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt { void** vt; u32 rc; };

struct Glob {
    u8 pad00[0x34];
    void* at34;
    u8 pad38[0x390 - 0x38];
    s32 off;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void* fn_1_19FE2C(void* ptr);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_2C418[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8;  // +0x08
    void* fC;  // +0x0C
    void* f10; // +0x10
    u8 pad14[0x1C - 0x14];
    void* f1C; // +0x1C
    void* f20; // +0x20
    u8 pad24[0x28 - 0x24];
    void* f28; // +0x28
    u8 pad2C[0x38 - 0x2C];
    void* f38; // +0x38
    u8 pad3C[0x40 - 0x3C];
    void* f40; // +0x40
    void* f44; // +0x44
};

extern "C" Obj* fn_1_1F72B8(Obj* p, s16 flag);

extern "C" s32 fn_1_1F71E8() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x58, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_80219D14;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_80218990;
        p->f1C = 0;
        p->vt = lbl_802155B8;
        p->f20 = 0;
        p->vt = lbl_80218628;
        p->f28 = 0;
        p->vt = lbl_1_data_2C418;
        p->f38 = 0;
        p->f40 = 0;
        p->f44 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1F72B8(p, 1);
    return r;
}

extern "C" Obj* fn_1_1F72B8(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2C418;
        releaseRef((Rt*)p->f44);
        releaseRef((Rt*)p->f40);
        releaseRef((Rt*)p->f38);
        p->vt = lbl_80218628;
        releaseRef((Rt*)p->f28);
        p->vt = lbl_802155B8;
        releaseRef((Rt*)p->f20);
        p->vt = lbl_80218990;
        releaseRef((Rt*)p->f1C);
        p->vt = lbl_80219D14;
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        p->vt = lbl_1_data_1E2F8;
        if (p->f8 != 0) {
            Rt* h = (Rt*)fn_1_19FE2C((char*)p + 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
    if (flag > 0)
        __dl__8igObjectFPv(p);
    return p;
}
