// REL unit .text 0x1FBB3C..0x1FBF08: instantiate (fn_1_1FBB3C, 0x88-byte
// object) and its destructor fn_1_1FBC04 in the same TU. Verified
// against the retail disassembly; shapes as in rel_1dac78.cpp and
// rel_1e5be8.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation,
// stores and releases; GC/2.7 lays out the nested destructor checks
// differently.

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
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_2CE84[];
}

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

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8;  // +0x08
    void* fC;  // +0x0C
    void* f10; // +0x10
    u8 pad14[0x1C - 0x14];
    void* f1C; // +0x1C
    u8 pad20[0x60 - 0x20];
    void* f60; // +0x60
    void* f64; // +0x64
    void* f68; // +0x68
    void* f6C; // +0x6C
    void* f70; // +0x70
    void* f74; // +0x74
    void* f78; // +0x78
    void* f7C; // +0x7C
    void* f80; // +0x80
};

extern "C" Obj* fn_1_1FBC04(Obj* p, s16 flag);

extern "C" s32 fn_1_1FBB3C() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x88, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_80219D14;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_80218990;
        p->f1C = 0;
        p->vt = lbl_1_data_2CE84;
        p->f60 = 0;
        p->f64 = 0;
        p->f68 = 0;
        p->f6C = 0;
        p->f70 = 0;
        p->f74 = 0;
        p->f78 = 0;
        p->f7C = 0;
        p->f80 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1FBC04(p, 1);
    return r;
}

extern "C" Obj* fn_1_1FBC04(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2CE84;
        releaseRef((Rt*)p->f80);
        releaseRef((Rt*)p->f7C);
        releaseRef((Rt*)p->f78);
        releaseRef((Rt*)p->f74);
        releaseRef((Rt*)p->f70);
        releaseRef((Rt*)p->f6C);
        releaseRef((Rt*)p->f68);
        releaseRef((Rt*)p->f64);
        releaseRef((Rt*)p->f60);
        p->vt = lbl_80218990;
        releaseRef((Rt*)p->f1C);
        p->vt = lbl_80219D14;
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        p->vt = lbl_1_data_1E2F8;
        releaseStr(p->f8);
    }
    if (flag > 0)
        __dl__8igObjectFPv(p);
    return p;
}
