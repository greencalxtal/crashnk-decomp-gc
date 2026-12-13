// REL unit .text 0x1E8BB8 (fn_1_1E8BB8): instantiate via igObject pool allocation.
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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
extern Glob* lbl_802329D0;
extern void* lbl_801FEB08[];
extern void* lbl_1_data_2A2D0[];
extern void* lbl_80200D10[];
extern void* lbl_80200DB0[];
extern void* lbl_1_data_2A548[];
void fn_1_1E61E4();
void fn_1_128F8();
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
    u8 pad8[12 - 8]; // +0x8
    void* fC; // +0xC
    void* f10; // +0x10
    u8 pad14[32 - 20]; // +0x14
    void* f20; // +0x20
    u8 pad24[40 - 36]; // +0x24
    void* f28; // +0x28
    void* f2C; // +0x2C
    void* f30; // +0x30
};

extern "C" s32 fn_1_1E8BB8() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(60, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_801FEB08;
        p->vt = lbl_1_data_2A2D0;
        p->vt = lbl_80200D10;
        p->fC = 0;
        p->f10 = 0;
        p->f20 = 0;
        p->f28 = 0;
        p->f2C = 0;
        p->vt = lbl_80200DB0;
        p->f30 = 0;
        p->vt = lbl_1_data_2A548;
        fn_80007024((char*)p + 52, (void*)fn_1_1E61E4, (void*)fn_1_128F8, 4, 2);
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2A548;
        fn_80006FAC((char*)p + 52, (void*)fn_1_128F8, 4, 2);
        p->vt = lbl_80200DB0;
        releaseRef((Rt*)p->f30);
        p->vt = lbl_80200D10;
        releaseRef((Rt*)p->f2C);
        releaseRef((Rt*)p->f28);
        releaseRef((Rt*)p->f20);
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        __dl__8igObjectFPv(p);
    }
    return r;
}
