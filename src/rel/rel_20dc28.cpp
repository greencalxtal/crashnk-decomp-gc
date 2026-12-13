// REL unit .text 0x20DC28 (fn_1_20DC28): instantiate via igObject pool allocation.
// Generated from the retail ctor/dtor store and release sequence (manual Obj shape
// as in rel_1dac78.cpp); body verified call-by-call against the retail asm.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation, stores,
// releases and calls; GC/2.7 lays the nested destructor checks out
// differently from retail's class-destructor chain.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt {
    void** vt;
    u32 rc;
};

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
void* fn_1_20DCE8(void* p, s16 flag);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_200C8[];
extern void* lbl_1_data_2EED0[];
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8; // +0x08
    void* fC; // +0x0C
    void* f10; // +0x10
    u8 pad14[0x1C - 0x14]; // +0x14
    void* f1C; // +0x1C
    void* f20; // +0x20
    void* f24; // +0x24
    u8 pad28[0x2C - 0x28]; // +0x28
    void* f2C; // +0x2C
    void* f30; // +0x30
};

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void releaseStr(void* ptr) {
    if (ptr) {
        Rt* h = (Rt*)((char*)ptr - 8);
        u32 n = h->rc - 1;
        h->rc = n;
        if (n == 0) fn_8006BD54(h->vt, h);
    }
}

extern "C" s32 fn_1_20DC28() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_80219D14;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_80218990;
        p->f1C = 0;
        p->vt = lbl_1_data_200C8;
        p->f20 = 0;
        p->f24 = 0;
        p->f2C = 0;
        p->f30 = 0;
        p->vt = lbl_1_data_2EED0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_20DCE8(p, 1);
    return r;
}
