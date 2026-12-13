// REL unit .text 0x1E24E8 (fn_1_1E24E8 fields + instantiate): meta field setup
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
extern void* lbl_80221670[];
extern void* lbl_8021FB78[];
extern void* lbl_1_data_29A88[];
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_55818;
extern char lbl_1_data_292E0[];
extern void* lbl_802426B8;
extern void* lbl_80239490;
extern void* lbl_8023ADA8;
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
    u8 pad8[40 - 8]; // +0x8
    void* f28; // +0x28
    void* f2C; // +0x2C
};

extern "C" void fn_1_1E24E8() {
    void* meta = lbl_1_bss_55818;
    char* base = lbl_1_data_292E0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 420, 10);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_802426B8 == 0)
        lbl_802426B8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_802426B8;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_80239490 == 0)
        lbl_80239490 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 56) = lbl_80239490;
    *(u8*)(f3 + 52) = 1;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 56) = lbl_8023ADA8;
    *(u8*)(f4 + 52) = 1;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 56) = lbl_8023ADA8;
    *(u8*)(f5 + 52) = 1;
    fn_80056738(meta, base + 584, base + 624, base + 664, idx);
}

extern "C" s32 fn_1_1E26A8() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(48, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_80221670;
        p->vt = lbl_8021FB78;
        p->vt = lbl_1_data_29A88;
        p->f28 = 0;
        p->f2C = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_29A88;
        releaseRef((Rt*)p->f2C);
        releaseRef((Rt*)p->f28);
        __dl__8igObjectFPv(p);
    }
    return r;
}
