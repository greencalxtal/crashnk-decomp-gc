// REL unit .text 0x1EB030 (fn_1_1EB030 fields + instantiate): meta field setup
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
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_1_data_240CC[];
extern void* lbl_1_data_2B288[];
void fn_8001F2FC(void* field, s32 n);
void fn_8003A1D4(void* field, float value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_58EE4;
extern char lbl_1_data_2A5F0[];
extern void* lbl_80240390;
extern void* lbl_1_bss_58E94;
extern void* lbl_80240A60;
extern void* lbl_80239430;
extern void* lbl_80239270;
extern void* lbl_80239280;
extern void* lbl_80233D00;
extern void* lbl_1_bss_565DC;
extern float lbl_1_rodata_173D0;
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
    u8 padC[16 - 12]; // +0xC
    void* f10; // +0x10
    void* f14; // +0x14
};

extern "C" void fn_1_1EB030() {
    void* meta = lbl_1_bss_58EE4;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 820, 13);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_80240390 == 0)
        lbl_80240390 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_80240390;
    *(u8*)(f0 + 52) = 1;
    *(u8*)(f0 + 38) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    fn_8001F2FC(f1, 1);
    *(u8*)(f1 + 38) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_1_bss_58E94 == 0)
        lbl_1_bss_58E94 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = lbl_1_bss_58E94;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 56) = lbl_80240A60;
    *(s32*)(f3 + 64) = 4;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_80239430 == 0)
        lbl_80239430 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 56) = lbl_80239430;
    *(s32*)(f4 + 64) = 4;
    *(u8*)(f4 + 38) = 0;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_80239270 == 0)
        lbl_80239270 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 56) = lbl_80239270;
    *(u8*)(f5 + 52) = 1;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    if (lbl_80239280 == 0)
        lbl_80239280 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f6 + 56) = lbl_80239280;
    *(u8*)(f6 + 52) = 1;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    if (lbl_80233D00 == 0)
        lbl_80233D00 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f7 + 56) = lbl_80233D00;
    *(u8*)(f7 + 52) = 1;
    *(u8*)(f7 + 38) = 0;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    if (lbl_80233D00 == 0)
        lbl_80233D00 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f8 + 56) = lbl_80233D00;
    *(u8*)(f8 + 52) = 1;
    *(u8*)(f8 + 38) = 0;
    u8* fA = (u8*)fn_80056674(meta, idx + 10);
    fn_8003A1D4(fA, lbl_1_rodata_173D0);
    u8* fB = (u8*)fn_80056674(meta, idx + 11);
    fn_8003A1D4(fB, lbl_1_rodata_173D0);
    u8* fC = (u8*)fn_80056674(meta, idx + 12);
    if (lbl_1_bss_565DC == 0)
        lbl_1_bss_565DC = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fC + 56) = lbl_1_bss_565DC;
    *(u8*)(fC + 38) = 0;
    fn_80056738(meta, base + 1092, base + 1144, base + 1196, idx);
}

extern "C" s32 fn_1_1EB3F4() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(24, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_1_data_240CC;
        p->vt = lbl_1_data_2B288;
        p->f10 = 0;
        p->f14 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2B288;
        releaseRef((Rt*)p->f14);
        releaseRef((Rt*)p->f10);
        p->vt = lbl_1_data_240CC;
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
