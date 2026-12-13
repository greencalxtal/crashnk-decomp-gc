// REL unit .text 0x1EBBB0 (fn_1_1EBBB0 fields + instantiate): meta field setup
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
extern Glob* lbl_802329D0;
extern void* lbl_1_data_247B0[];
extern void* lbl_1_data_2B448[];
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_58F28;
extern char lbl_1_data_2A5F0[];
extern void* lbl_80240A60;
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
    void* f14; // +0x14
};

extern "C" void fn_1_1EBBB0() {
    void* meta = lbl_1_bss_58F28;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1360, 2);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_80240A60;
    fn_80056738(meta, base + 1408, base + 1416, base + 1424, idx);
}

extern "C" s32 fn_1_1EBC70() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(32, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_247B0;
        p->f8 = 0;
        p->vt = lbl_1_data_2B448;
        p->fC = 0;
        p->f10 = 0;
        p->f14 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2B448;
        releaseRef((Rt*)p->f14);
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        p->vt = lbl_1_data_247B0;
        releaseRef((Rt*)p->f8);
        __dl__8igObjectFPv(p);
    }
    return r;
}
