// REL unit .text 0x1ED3AC (fn_1_1ED3AC fields + instantiate): meta field setup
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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_801F7788[];
extern void* lbl_1_data_2AE34[];
extern void* lbl_1_data_2B350[];
void fn_1_E956C();
void fn_1_11974();
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern u8 lbl_1_bss_58968[];
extern char lbl_1_data_2A5F0[];
extern void* lbl_802408D8;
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
    u8 padC[24 - 12]; // +0xC
    void* f18; // +0x18
};

extern "C" void fn_1_1ED3AC() {
    void* meta = *(void**)(lbl_1_bss_58968 + 1568);
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1852, 6);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (*(void**)(lbl_1_bss_58968 + 1484) == 0)
        *(void**)(lbl_1_bss_58968 + 1484) = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = *(void**)(lbl_1_bss_58968 + 1484);
    *(u8*)(f0 + 52) = 1;
    *(u8*)(f0 + 38) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (*(void**)(lbl_1_bss_58968 + 1404) == 0)
        *(void**)(lbl_1_bss_58968 + 1404) = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = *(void**)(lbl_1_bss_58968 + 1404);
    *(u8*)(f1 + 52) = 1;
    *(u8*)(f1 + 38) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_802408D8 == 0)
        lbl_802408D8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = lbl_802408D8;
    *(u8*)(f2 + 52) = 1;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_802408D8 == 0)
        lbl_802408D8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 56) = lbl_802408D8;
    *(s32*)(f3 + 64) = 4;
    *(u8*)(f3 + 52) = 1;
    fn_80056738(meta, base + 1936, base + 1960, base + 1984, idx);
}

extern "C" s32 fn_1_1ED568() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(48, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_801F7788;
        p->vt = lbl_1_data_2AE34;
        p->vt = lbl_1_data_2B350;
        p->f18 = 0;
        fn_80007024((char*)p + 28, (void*)fn_1_E956C, (void*)fn_1_11974, 4, 4);
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2B350;
        fn_80006FAC((char*)p + 28, (void*)fn_1_11974, 4, 4);
        releaseRef((Rt*)p->f18);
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
