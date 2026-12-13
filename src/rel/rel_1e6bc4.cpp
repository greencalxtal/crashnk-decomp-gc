// REL unit .text 0x1E6BC4 (fn_1_1E6BC4 fields + instantiate): meta field setup
// and the instantiate function it is paired with (see the fn_80057240 callers).
// Generated from the retail call/store sequences (fields shape as in rel_1df384.cpp,
// instantiate shape as in rel_1dac78.cpp); verified call-by-call against the asm.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation, stores,
// releases and calls; GC/2.7 lays the nested destructor checks out
// differently from retail's class-destructor chain (and rematerialises
// the fields-init string-table base in the fields functions).

typedef unsigned char u8;
typedef unsigned short u16;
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
Rt* fn_1_19FE2C(void* h);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_2A1EC[];
void fn_80045A94(void* field, s32 value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_5668C;
extern char lbl_1_data_29C18[];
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
    void* f8; // +0x8
    void* fC; // +0xC
    void* f10; // +0x10
    u8 pad14[28 - 20]; // +0x14
    void* f1C; // +0x1C
    void* f20; // +0x20
    u8 pad24[40 - 36]; // +0x24
    void* f28; // +0x28
    u8 pad2C[84 - 44]; // +0x2C
    void* f54; // +0x54
};

extern "C" Obj* fn_1_1E6D40(Obj* p, s16 flag);

extern "C" void fn_1_1E6BC4() {
    void* meta = lbl_1_bss_5668C;
    char* base = lbl_1_data_29C18;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1120, 5);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    fn_80045A94(f1, 1);
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    fn_80045A94(f2, 2);
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    fn_80045A94(f3, 3);
    fn_80056738(meta, base + 1200, base + 1220, base + 1240, idx);
}

extern "C" s32 fn_1_1E6C78() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(88, 0);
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
        p->vt = lbl_1_data_2A1EC;
        p->f54 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1E6D40(p, 1);
    return r;
}

extern "C" Obj* fn_1_1E6D40(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2A1EC;
        releaseRef((Rt*)p->f54);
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
        if (p->f8) {
            Rt* h = fn_1_19FE2C(&p->f8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
    if (flag > 0)
        __dl__8igObjectFPv(p);
    return p;
}
