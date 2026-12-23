// REL unit .text 0x20B6E4..0x20B9F0: meta field registration, a lazy enum
// lookup and the default-word probe of the env texture container (0x74 bytes).
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
void fn_8001F2FC(void* field, int value);
void* fn_80054328(void* a, void* b, void* c, int n);
void fn_80007024(void* array, void (*ctor)(), void (*dtor)(), u32 size, u32 count);
void fn_80006FAC(void* array, void (*dtor)(), u32 size, u32 count);
void fn_1_1296C();
void fn_1_1D32A8();
void fn_1_20B9F0();
void fn_1_40C28();
extern void* lbl_1_bss_5CA18[];  // meta object
extern void* lbl_1_bss_5CA28;
extern char lbl_1_data_2E600[];
extern char lbl_801FEB08[];
extern char lbl_1_data_2A2D0[];
extern char lbl_802030F8[];
extern char lbl_80203738[];
extern char lbl_1_data_2E83C[];
}

struct Base0 : ObjBase {
    Base0() {
        vt = (void**)lbl_801FEB08;
        vt = (void**)lbl_1_data_2A2D0;
    }
};

struct Base1 : Base0 {
    u8 pad08[4];
    RefT rC;  // 0x0C
    u8 pad10[0x20];
    RefT r30;  // 0x30
    u8 pad34[4];
    RefT r38;  // 0x38
    u8 pad3C[4];
    RefT r40;  // 0x40
    u8 pad44[4];
    Base1() {
        vt = (void**)lbl_802030F8;
        rC.p = 0;
        r30.p = 0;
        r38.p = 0;
        r40.p = 0;
    }
    ~Base1() { vt = (void**)lbl_802030F8; }
};

struct Base2 : Base1 {
    u32 a48[6];  // 0x48
    u8 pad60[8];
    Base2() {
        vt = (void**)lbl_80203738;
        fn_80007024(a48, fn_1_1D32A8, fn_1_1296C, 4, 6);
    }
    ~Base2() {
        vt = (void**)lbl_80203738;
        fn_80006FAC(a48, fn_1_1296C, 4, 6);
    }
};

struct EnvTex : Base2 {
    u32 a68[2];  // 0x68
    u8 pad70[4];
    EnvTex() {
        vt = (void**)lbl_1_data_2E83C;
        fn_80007024(a68, fn_1_20B9F0, fn_1_40C28, 4, 2);
    }
    ~EnvTex() {
        vt = (void**)lbl_1_data_2E83C;
        fn_80006FAC(a68, fn_1_40C28, 4, 2);
    }
};

#pragma opt_propagation off
extern "C" void fn_1_X0020B6E4() {
    char* str = lbl_1_data_2E600;
    void* m = lbl_1_bss_5CA18[0];
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x120, 1);
    fn_8001F2FC(fn_80056674(m, idx), 1);
    fn_80056738(m, str + 0x130, str + 0x134, str + 0x138, idx);
}

extern "C" void* fn_1_X0020B770() {
    char* str = lbl_1_data_2E600;
    if (lbl_1_bss_5CA28 == 0) {
        lbl_1_bss_5CA28 =
            fn_80054328(str + 0x1CC, str + 0x1AC, str + 0x1BC, 4);
    }
    return lbl_1_bss_5CA28;
}

extern "C" u32 fn_1_20B7CC() {
    EnvTex* obj = new EnvTex;
    u32 value = *(u32*)((char*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
