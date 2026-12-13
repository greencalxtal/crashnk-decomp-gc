// REL unit .text 0x20987C..0x209C50: meta field setup (fn_1_20987C) and
// its paired instantiate (fn_1_209AA4, 0x44-byte object). Verified
// against the retail disassembly; shapes as in rel_1df384.cpp and
// rel_1dac78.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores and
// releases; GC/2.7 rematerialises the string-table base in the fields
// function and lays out the instantiate destructor differently.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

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
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void fn_80069550(void* field, const char* name);
extern void* lbl_1_bss_5C5C8;
extern void* lbl_1_bss_5C5E4;
extern void* lbl_80233368;
extern void* lbl_8023EBE8;
extern void* lbl_802420A0;
extern void* lbl_802422C8;
extern Glob* lbl_802329D0;
extern void* lbl_1_data_24230[];
extern void* lbl_1_data_2E3C8[];
extern char lbl_1_data_2E230[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_20987C() {
    void* meta = lbl_1_bss_5C5C8;
    char* base = lbl_1_data_2E230;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x24, 6);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_802420A0 == 0)
        lbl_802420A0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 0x38) = lbl_802420A0;
    *(u8*)(f0 + 0x34) = 1;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_802422C8 == 0)
        lbl_802422C8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 0x38) = lbl_802422C8;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_1_bss_5C5E4 == 0)
        lbl_1_bss_5C5E4 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 0x38) = lbl_1_bss_5C5E4;
    *(u8*)(f2 + 0x34) = 1;
    fn_80069550(fn_80056674(meta, idx + 3), 0);
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_80233368 == 0)
        lbl_80233368 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 0x38) = lbl_80233368;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_8023EBE8 == 0)
        lbl_8023EBE8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 0x38) = lbl_8023EBE8;
    *(u8*)(f5 + 0x34) = 1;
    fn_80056738(meta, base + 0x88, base + 0xA0, base + 0xB8, idx);
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8;  // +0x08
    u8 pad0C[0x28 - 0x0C];
    void* f28; // +0x28
    void* f2C; // +0x2C
    u8 pad30[0x38 - 0x30];
    void* f38; // +0x38
    void* f3C; // +0x3C
};

extern "C" s32 fn_1_209AA4() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x44, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_24230;
        p->f8 = 0;
        p->f28 = 0;
        p->vt = lbl_1_data_2E3C8;
        p->f2C = 0;
        p->f38 = 0;
        p->f3C = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2E3C8;
        releaseRef((Rt*)p->f3C);
        releaseRef((Rt*)p->f38);
        releaseRef((Rt*)p->f2C);
        p->vt = lbl_1_data_24230;
        releaseRef((Rt*)p->f28);
        releaseRef((Rt*)p->f8);
        __dl__8igObjectFPv(p);
    }
    return r;
}
