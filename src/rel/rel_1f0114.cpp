// REL unit .text 0x1F0114 (fn_1_1F0114): instantiate via igObject pool allocation.
// Generated from the retail ctor/dtor store and release sequence (manual Obj shape
// as in rel_1dac78.cpp); body verified call-by-call against the retail asm.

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
void fn_800A66FC(void* m);
void* fn_1_1F01E0(void* p, s16 flag);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_2B778[];
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8; // +0x8
    void* fC; // +0xC
    void* f10; // +0x10
    u8 pad14[28 - 20]; // +0x14
    void* f1C; // +0x1C
    void* f20; // +0x20
    u8 pad24[40 - 36]; // +0x24
    void* f28; // +0x28
};

extern "C" s32 fn_1_1F0114() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(140, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_80219D14;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_80218990;
        p->f1C = 0;
        p->vt = lbl_802155B8;
        p->f20 = 0;
        p->vt = lbl_80218628;
        p->f28 = 0;
        p->vt = lbl_1_data_2B778;
        fn_800A66FC((char*)p + 76);
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1F01E0((char*)p, 1);
    return r;
}
