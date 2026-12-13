// REL unit .text 0x20B6E4..0x20B9F0: meta field setup
// (fn_1_X0020B6E4), lazy pooled accessor (fn_1_X0020B770) and the
// paired instantiate (fn_1_20B7CC, 0x74-byte object with fn_80007024
// array members at +0x48/+0x68). Verified against the retail
// disassembly: fn_80007024 takes (ptr, ctor, dtor, 4, count) with the
// ctor in r4 and the dtor in r5. Shapes as in rel_1df384.cpp and
// rel_20ac40.cpp.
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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_8001F2FC(void* field, s32 n);
void* fn_80054328(const char* a, const char* b, const char* c, s32 n);
void fn_1_1D32A8();
void fn_1_1296C();
void fn_1_20B9F0();
void fn_1_40C28();
extern void* lbl_1_bss_5CA18;
extern void* lbl_1_bss_5CA28;
extern Glob* lbl_802329D0;
extern void* lbl_801FEB08[];
extern void* lbl_1_data_2A2D0[];
extern void* lbl_802030F8[];
extern void* lbl_80203738[];
extern void* lbl_1_data_2E83C[];
extern char lbl_1_data_2E600[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_X0020B6E4() {
    void* meta = lbl_1_bss_5CA18;
    char* base = lbl_1_data_2E600;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x120, 1);
    fn_8001F2FC(fn_80056674(meta, idx), 1);
    fn_80056738(meta, base + 0x130, base + 0x134, base + 0x138, idx);
}

extern "C" void* fn_1_X0020B770() {
    if (lbl_1_bss_5CA28 == 0)
        lbl_1_bss_5CA28 = fn_80054328(lbl_1_data_2E600 + 0x1CC, lbl_1_data_2E600 + 0x1AC, lbl_1_data_2E600 + 0x1BC, 4);
    return lbl_1_bss_5CA28;
}

struct Obj {
    void** vt; // +0x00
    u8 pad04[0x0C - 4];
    void* fC;  // +0x0C
    u8 pad10[0x30 - 0x10];
    void* f30; // +0x30
    u8 pad34[0x38 - 0x34];
    void* f38; // +0x38
    u8 pad3C[0x40 - 0x3C];
    void* f40; // +0x40
    u8 pad44[0x48 - 0x44];
    u8 arr48[0x68 - 0x48]; // +0x48
    u8 arr68[0x74 - 0x68]; // +0x68
};

extern "C" s32 fn_1_20B7CC() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x74, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_801FEB08;
        p->vt = lbl_1_data_2A2D0;
        p->vt = lbl_802030F8;
        p->fC = 0;
        p->f30 = 0;
        p->f38 = 0;
        p->f40 = 0;
        p->vt = lbl_80203738;
        fn_80007024(p->arr48, (void*)fn_1_1D32A8, (void*)fn_1_1296C, 4, 6);
        p->vt = lbl_1_data_2E83C;
        fn_80007024(p->arr68, (void*)fn_1_20B9F0, (void*)fn_1_40C28, 4, 2);
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2E83C;
        fn_80006FAC(p->arr68, (void*)fn_1_40C28, 4, 2);
        p->vt = lbl_80203738;
        fn_80006FAC(p->arr48, (void*)fn_1_1296C, 4, 6);
        p->vt = lbl_802030F8;
        releaseRef((Rt*)p->f40);
        releaseRef((Rt*)p->f38);
        releaseRef((Rt*)p->f30);
        releaseRef((Rt*)p->fC);
        __dl__8igObjectFPv(p);
    }
    return r;
}
