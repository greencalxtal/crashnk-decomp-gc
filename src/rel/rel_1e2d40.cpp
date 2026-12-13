// REL unit .text 0x1E2D40 (fn_1_1E2D40): instantiate via igObject pool allocation.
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
extern Glob* lbl_802329D0;
extern void* lbl_1_data_297D0[];
extern void* lbl_1_data_29780[];
extern void* lbl_1_data_29730[];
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
    u8 pad14[40 - 20]; // +0x14
    void* f28; // +0x28
    void* f2C; // +0x2C
};

extern "C" s32 fn_1_1E2D40() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(48, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_297D0;
        p->f8 = 0;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_1_data_29780;
        p->f28 = 0;
        p->f2C = 0;
        p->vt = lbl_1_data_29730;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_29730;
        p->vt = lbl_1_data_29780;
        releaseRef((Rt*)p->f2C);
        releaseRef((Rt*)p->f28);
        p->vt = lbl_1_data_297D0;
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        releaseRef((Rt*)p->f8);
        __dl__8igObjectFPv(p);
    }
    return r;
}
