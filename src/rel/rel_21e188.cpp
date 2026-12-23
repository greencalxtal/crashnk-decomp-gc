// REL unit .text 0x21E188..0x21E280: meta field registration (fn_1_21E188).
// fn_80056B18 is called with r4 holding only the high half of
// lbl_1_data_31308 (retail reads an unset register; the callee takes the meta
// object alone).
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
extern FRt* lbl_1_bss_5E568;
extern char lbl_1_data_31308[];
void fn_8003A1D4(FField* f, float v);
extern float lbl_1_rodata_17894;
}

extern "C" void fn_1_21E188() {
    char* str = lbl_1_data_31308;
    FRt* m = lbl_1_bss_5E568;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x3F4, 6);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 1), lbl_1_rodata_17894);
    fn_80056738(m, str + 0x434, str + 0x44C, str + 0x464, idx);
}

// Instantiate: allocate, construct, read the class-size word, free.
extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
extern char lbl_1_data_3183C[];
}

struct Obj390 {
    u8 pad0[0x390];
    s32 off;
};

struct Obj14 {
    void* vt;
    u8 pad4[0x10];
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    Obj14() {
        __ct__8igObjectFv(this);
        vt = lbl_1_data_3183C;
    }
};

extern "C" s32 fn_1_21E218() {
    Obj14* p = new Obj14;
    s32 r = *(s32*)((char*)p + ((Obj390*)lbl_802329D0)->off);
    delete p;
    return r;
}
