// REL unit .text 0x23E70C..0x23E9EC: fn_1_23E70C registers
// the 23E3A4/23E3E0 pool callbacks, runs the SFD work-size
// calc into a stack struct and stores fn_1_23E3A4's result
// in lbl_1_bss_65938; fn_1_23E810 builds the coefficient
// table, repeats the calc and opens the singleton through
// fn_801E05B8; fn_1_23E90C tears it down (slots
// 0x1C/0x40/0x14); fn_1_23E9A8 releases 65938. Struct field
// offsets/stores read from the retail asm.

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_17B40;
extern s32 lbl_1_bss_65938;
extern void** lbl_1_bss_65944;
extern char lbl_1_data_34710[];

extern "C" {
void fn_1_23E70C();
void fn_1_23E810(void* arg0, s32 arg1);
s32 fn_1_23E90C(void* arg0);
void fn_1_23E9A8();
void fn_1_23E708();
s32 fn_1_23E3A4(int a, s32 b);
void fn_1_23E3E0(int a, s32 b);
void fn_1_23E628(void* arg0);
void fn_801DFF20(void* a, void* b, int zero);
void fn_801A5D0C(int zero);
void fn_801A5674(int zero);
void fn_801A588C(void* a, int zero);
void fn_801A5DF0(int a, int b, int c);
void fn_801982A4();
void* memset(void* dst, int val, u32 n);
void fn_801E2BDC(void* a, int one);
s32 mwPlyCalcWorkCprmSfd(void* a, int b, int c, int d, int e);
void fn_801E2B18();
void fn_801A55B4();
void* fn_801E05B8(void* a);
void fn_1_13A2DC(void* dst, int size, void* fmt, ...);
}

extern "C" void fn_1_23E70C() {
    fn_801DFF20((void*)fn_1_23E3A4, (void*)fn_1_23E3E0, 0);
    fn_801A5D0C(0);
    fn_801A5674(0);
    fn_801A588C((void*)fn_1_23E708, 0);
    fn_801A5DF0(0x4100, 0x2000, 2);
    fn_801982A4();
    char bufA[0x20];
    memset(bufA, 0, 0x20);
    *(f32*)(bufA + 0) = lbl_1_rodata_17B40;
    *(s32*)(bufA + 4) = 1;
    *(s32*)(bufA + 8) = 1;
    *(s32*)(bufA + 0xC) = 0;
    fn_801E2BDC(bufA, 1);
    char bufB[0x30];
    memset(bufB, 0, 0x30);
    *(s32*)(bufB + 0x20) = 0;
    *(s32*)(bufB + 0) = 3;
    *(s32*)(bufB + 4) = 0x3D0900;
    *(s32*)(bufB + 8) = 0x100;
    *(s32*)(bufB + 0xC) = 0x100;
    *(s32*)(bufB + 0x10) = 1;
    *(s32*)(bufB + 0x14) = 1;
    s32 work = mwPlyCalcWorkCprmSfd(bufB, 0x100, 0x3D0900, 3, 0);
    *(s32*)(bufB + 0x1C) = work;
    lbl_1_bss_65938 = fn_1_23E3A4(0, work);
}

extern "C" void fn_1_23E810(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (*lbl_1_bss_65944 != 0) {
        ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0xC / 4](arg0_);
    }
    fn_1_23E628(arg0_);
    char bufB[0x30];
    memset(bufB, 0, 0x30);
    *(s32*)(bufB + 0x20) = 0;
    *(s32*)(bufB + 0) = 3;
    *(s32*)(bufB + 4) = 0x3D0900;
    *(s32*)(bufB + 8) = 0x100;
    *(s32*)(bufB + 0xC) = 0x100;
    *(s32*)(bufB + 0x10) = 1;
    *(s32*)(bufB + 0x14) = 1;
    s32 work = mwPlyCalcWorkCprmSfd(bufB, 0x100, 0x3D0900, 3, 0);
    *(s32*)(bufB + 0x1C) = work;
    *(s32*)(bufB + 0x18) = lbl_1_bss_65938;
    *lbl_1_bss_65944 = fn_801E05B8(bufB);
    fn_1_13A2DC(arg0 + 8, 0x80, lbl_1_data_34710, (void*)arg1);
    ((void (**)(void*, void*))((char*)*(void**)(arg0 + 4)))[0x3C / 4](
        arg0_, arg0 + 8);
}

extern "C" s32 fn_1_23E90C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* obj = *(void**)*lbl_1_bss_65944;
    ((void (**)(void*, void*))*(void**)obj)[0x1C / 4](
        *lbl_1_bss_65944, obj);
    ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0x40 / 4](arg0_);
    void* obj2 = *(void**)*lbl_1_bss_65944;
    ((void (**)(void*, void*))*(void**)obj2)[0x14 / 4](
        *lbl_1_bss_65944, obj2);
    *lbl_1_bss_65944 = 0;
    fn_801DFF20((void*)fn_1_23E3A4, (void*)fn_1_23E3E0, 0);
    return 1;
}

extern "C" void fn_1_23E9A8() {
    fn_801E2B18();
    fn_801A55B4();
    fn_1_23E3E0(0, lbl_1_bss_65938);
    lbl_1_bss_65938 = 0;
}
