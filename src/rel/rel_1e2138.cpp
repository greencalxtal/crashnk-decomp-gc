// REL unit .text 0x1E2138 (fn_1_1E2138): instantiate via igObject pool allocation.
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
extern void* lbl_1_data_24230[];
extern void* lbl_1_data_29B44[];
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
    u8 padC[40 - 12]; // +0xC
    void* f28; // +0x28
    u8 pad2C[48 - 44]; // +0x2C
    void* f30; // +0x30
    u8 pad34[60 - 52]; // +0x34
    void* f3C; // +0x3C
    void* f40; // +0x40
    void* f44; // +0x44
};

extern "C" s32 fn_1_1E2138() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(84, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_24230;
        p->f8 = 0;
        p->f28 = 0;
        p->vt = lbl_1_data_29B44;
        p->f30 = 0;
        p->f3C = 0;
        p->f40 = 0;
        p->f44 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_29B44;
        releaseRef((Rt*)p->f44);
        releaseRef((Rt*)p->f40);
        releaseRef((Rt*)p->f3C);
        releaseRef((Rt*)p->f30);
        p->vt = lbl_1_data_24230;
        releaseRef((Rt*)p->f28);
        releaseRef((Rt*)p->f8);
        __dl__8igObjectFPv(p);
    }
    return r;
}
