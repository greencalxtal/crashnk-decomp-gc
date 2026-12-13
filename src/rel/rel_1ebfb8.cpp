// REL unit .text 0x1EBFB8 (fn_1_1EBFB8 fields + instantiate): meta field setup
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
void fn_8006BD54(void* block, void* header);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_801F7788[];
extern void* lbl_1_data_2AE34[];
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_58F34;
extern char lbl_1_data_2A5F0[];
extern void* lbl_8023F728;
extern void* lbl_80240A60;
extern void* lbl_80239430;
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8; // +0x8
};

extern "C" void fn_1_1EBFB8() {
    void* meta = lbl_1_bss_58F34;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1460, 5);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_8023F728 == 0)
        lbl_8023F728 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_8023F728;
    *(u8*)(f0 + 52) = 1;
    *(u8*)(f0 + 38) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_80240A60;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_80239430 == 0)
        lbl_80239430 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = lbl_80239430;
    *(u8*)(f2 + 38) = 0;
    fn_80056738(meta, base + 1532, base + 1552, base + 1572, idx);
}

extern "C" s32 fn_1_1EC128() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(24, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_801F7788;
        p->vt = lbl_1_data_2AE34;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2AE34;
        p->vt = lbl_801F7788;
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
