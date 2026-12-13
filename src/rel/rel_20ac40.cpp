// REL units .text 0x20AC40..0x20AE10: instantiate (fn_1_20AC40, 0x50-byte
// object with two fn_80007024 array members at +0x40/+0x48) and its
// destructor fn_1_20AD64 (fn_80006FAC array destruction, the
// fn_1_20AE10 base teardown). Verified against the retail
// disassembly: fn_80007024 takes (ptr, ctor, dtor, 4, 2) with the
// ctor in r4 and the dtor in r5. Shapes as in rel_1e5be8.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation,
// stores, array ctor/dtor calls and releases; GC/2.7 scheduling
// differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
void* fn_1_20AE10(void* p, s32 flag);
void fn_1_20AE04();
void fn_1_1F1348();
void fn_1_20ADF8();
void fn_1_40C9C();
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_8021B000[];
extern void* lbl_8021B600[];
extern void* lbl_1_data_2E940[];
extern void* lbl_1_data_2EAE4[];
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8;  // +0x08
    void* fC;  // +0x0C
    void* f10; // +0x10
    u8 pad14[0x1C - 0x14];
    void* f1C; // +0x1C
    u8 pad20[0x24 - 0x20];
    void* f24; // +0x24
    void* f28; // +0x28
    void* f2C; // +0x2C
    void* f30; // +0x30
    void* f34; // +0x34
    void* f38; // +0x38
    void* f3C; // +0x3C
    u8 arr40[8]; // +0x40
    u8 arr48[8]; // +0x48
};

extern "C" Obj* fn_1_20AD64(Obj* p, s16 flag);

extern "C" s32 fn_1_20AC40() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_80219D14;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_80218990;
        p->f1C = 0;
        p->vt = lbl_8021B000;
        p->vt = lbl_8021B600;
        p->f24 = 0;
        p->f28 = 0;
        p->f2C = 0;
        p->f30 = 0;
        p->vt = lbl_1_data_2E940;
        p->f34 = 0;
        p->f38 = 0;
        p->f3C = 0;
        p->vt = lbl_1_data_2EAE4;
        fn_80007024(p->arr40, (void*)fn_1_20AE04, (void*)fn_1_1F1348, 4, 2);
        fn_80007024(p->arr48, (void*)fn_1_20ADF8, (void*)fn_1_40C9C, 4, 2);
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_20AD64(p, 1);
    return r;
}

extern "C" Obj* fn_1_20AD64(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2EAE4;
        fn_80006FAC(p->arr48, (void*)fn_1_40C9C, 4, 2);
        fn_80006FAC(p->arr40, (void*)fn_1_1F1348, 4, 2);
        fn_1_20AE10(p, 0);
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}
