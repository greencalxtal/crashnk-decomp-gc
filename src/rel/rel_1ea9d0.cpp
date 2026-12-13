// REL unit .text 0x1EA9D0 (fn_1_1EA9D0 fields + instantiate): meta field setup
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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_247B0[];
extern void* lbl_1_data_2B060[];
void fn_1_E956C();
void fn_1_11974();
void fn_1_1EAE54();
void fn_1_198E6C();
void fn_80045A94(void* field, s32 value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_58EC8;
extern char lbl_1_data_2A5F0[];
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
    u8 pad10[20 - 16]; // +0x10
    void* f14; // +0x14
    u8 pad18[56 - 24]; // +0x18
    void* f38; // +0x38
    void* f3C; // +0x3C
    void* f40; // +0x40
    void* f44; // +0x44
    u8 pad48[84 - 72]; // +0x48
    void* f54; // +0x54
};

extern "C" Obj* fn_1_1EAB50(Obj* p, s16 flag);

extern "C" void fn_1_1EA9D0() {
    void* meta = lbl_1_bss_58EC8;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 656, 4);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_80045A94(f0, 640);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    fn_80045A94(f1, 448);
    fn_80056738(meta, base + 712, base + 728, base + 744, idx);
}

extern "C" s32 fn_1_1EAA70() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(120, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_247B0;
        p->f8 = 0;
        p->vt = lbl_1_data_2B060;
        p->fC = 0;
        p->f14 = 0;
        fn_80007024((char*)p + 24, (void*)fn_1_E956C, (void*)fn_1_11974, 4, 4);
        fn_80007024((char*)p + 40, (void*)fn_1_1EAE54, (void*)fn_1_198E6C, 4, 4);
        p->f38 = 0;
        p->f3C = 0;
        p->f40 = 0;
        p->f44 = 0;
        p->f54 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1EAB50(p, 1);
    return r;
}

extern "C" Obj* fn_1_1EAB50(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2B060;
        releaseRef((Rt*)p->f54);
        releaseRef((Rt*)p->f44);
        releaseRef((Rt*)p->f40);
        releaseRef((Rt*)p->f3C);
        releaseRef((Rt*)p->f38);
        fn_80006FAC((char*)p + 40, (void*)fn_1_198E6C, 4, 4);
        fn_80006FAC((char*)p + 24, (void*)fn_1_11974, 4, 4);
        releaseRef((Rt*)p->f14);
        releaseRef((Rt*)p->fC);
        p->vt = lbl_1_data_247B0;
        releaseRef((Rt*)p->f8);
    }
    if (flag > 0)
        __dl__8igObjectFPv(p);
    return p;
}
