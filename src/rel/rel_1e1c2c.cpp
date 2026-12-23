// REL unit .text 0x1E1C2C (fn_1_1E1C88): instantiate via igObject pool allocation.
// Generated from the retail ctor/dtor store and release sequence (manual Obj shape
// as in rel_1dac78.cpp); body verified call-by-call against the retail asm.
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
void* fn_80054328(void* a, void* b, void* c, int n);
extern Glob* lbl_802329D0;
extern void* lbl_1_bss_557E8;
extern char lbl_1_data_292E0[];
extern void* lbl_1_data_1E2F8[];
extern void* lbl_1_data_299D4[];
extern void* lbl_8021EB20[];
extern void* lbl_1_data_29BB8[];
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
    u8 padC[20 - 12]; // +0xC
    void* f14; // +0x14
    u8 pad18[28 - 24]; // +0x18
    void* f1C; // +0x1C
    void* f20; // +0x20
};

extern "C" void* fn_1_1E1C2C() {
    if (lbl_1_bss_557E8 == 0)
        lbl_1_bss_557E8 = fn_80054328(lbl_1_data_292E0 + 244, lbl_1_data_292E0 + 220, lbl_1_data_292E0 + 232, 3);
    return lbl_1_bss_557E8;
}

extern "C" s32 fn_1_1E1C88() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(52, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_1_data_299D4;
        p->f14 = 0;
        p->vt = lbl_8021EB20;
        p->f1C = 0;
        p->f20 = 0;
        p->vt = lbl_1_data_29BB8;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_29BB8;
        p->vt = lbl_8021EB20;
        releaseRef((Rt*)p->f20);
        releaseRef((Rt*)p->f1C);
        p->vt = lbl_1_data_299D4;
        releaseRef((Rt*)p->f14);
        p->vt = lbl_1_data_1E2F8;
        if (p->f8) {
            Rt* h = (Rt*)((char*)p->f8 - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
        __dl__8igObjectFPv(p);
    }
    return r;
}
