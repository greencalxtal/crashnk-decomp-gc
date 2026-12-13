// REL unit .text 0x1E3618 (fn_1_1E3618): instantiate via igObject pool allocation.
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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
extern Glob* lbl_802329D0;
extern void* lbl_8021F44C[];
extern void* lbl_8021F3F8[];
extern void* lbl_1_data_29AEC[];
void fn_1_F5C4C();
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
};

extern "C" s32 fn_1_1E3618() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(100, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_8021F44C;
        p->vt = lbl_8021F3F8;
        fn_80007024((char*)p + 8, (void*)fn_1_F5C4C, 0, 16, 4);
        p->vt = lbl_1_data_29AEC;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    __dl__8igObjectFPv(p);
    return r;
}
