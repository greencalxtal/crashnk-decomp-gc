// REL unit .text 0x1F295C (fn_1_1F295C): instantiate via igObject pool allocation.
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
extern void* lbl_801FEB08[];
extern void* lbl_1_data_2A2D0[];
extern void* lbl_802021F8[];
extern void* lbl_1_data_2BD94[];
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
    u8 pad8[16 - 8]; // +0x8
    void* f10; // +0x10
};

extern "C" s32 fn_1_1F295C() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(48, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_801FEB08;
        p->vt = lbl_1_data_2A2D0;
        p->vt = lbl_802021F8;
        p->f10 = 0;
        p->vt = lbl_1_data_2BD94;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2BD94;
        p->vt = lbl_802021F8;
        releaseRef((Rt*)p->f10);
        __dl__8igObjectFPv(p);
    }
    return r;
}
