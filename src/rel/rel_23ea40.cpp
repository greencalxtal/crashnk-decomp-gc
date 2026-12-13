// REL unit .text 0x23EA40..0x23EDF0: fn_1_23EA40/fn_1_23EA8C
// are the base/derived ctors stamping lbl_1_data_3478C and
// zeroing +0x18AC/+0x18B0 (word) and +0x18B4 (byte);
// fn_1_23EAFC is the SFD init (pool callbacks, 59.94f rate
// struct); fn_1_23EB9C opens the singleton: slot 0xC/0x2C
// pumps on *(arg0+4), work calc with arg0+0x90/+0x94 fields,
// fn_801E05B8 singleton, slot 0x18 seed, frame-rate gate
// (fn_80082228*200.0f or -0x3C0) into slot 0x2C;
// fn_1_23ED74 tears it down. Call arguments checked against
// the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern float lbl_1_rodata_17B48;
extern float lbl_1_rodata_17B4C;
extern float lbl_1_rodata_17B50;
extern float lbl_1_rodata_17B54;
extern void* lbl_1_bss_43CDC;
extern s32 lbl_1_bss_65938;
extern void** lbl_1_bss_65944;
extern char lbl_1_data_34760[];
extern char lbl_1_data_3478C[];

extern "C" {
void* fn_1_23EA40(void* arg0, s32 arg1);
void* fn_1_23EA8C(void* arg0, s16 arg1);
void fn_1_23EAFC();
s32 fn_1_23EB9C(void* arg0, s32 arg1);
s32 fn_1_23ED74(void* arg0);
void fn_1_23E708();
void fn_1_23DD50(void* arg0, s32 arg1);
void fn_1_23E048(void* arg0, int zero);
s32 fn_1_23E3A4(int a, s32 b);
void fn_1_23E3E0(int a, s32 b, void* c);
void fn_1_23EE14(void* arg0);
void fn_80006E00(void* arg0);
f64 fn_80082228();
void fn_801982A4();
void fn_801A5674(int zero);
void fn_801A588C(void* a, int zero);
void fn_801A5D0C(int zero);
void fn_801A5DF0(int a, int b, int c);
void fn_801DFF20(void* a, void* b, int zero);
void* fn_801E05B8(void* a);
void fn_801E2BDC(void* a, int one);
void* memset(void* dst, int val, u32 n);
s32 mwPlyCalcWorkCprmSfd(void* a, s32 b);
void fn_1_13A2DC(void* dst, int size, void* fmt, ...);
}

extern "C" void* fn_1_23EA40(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23DD50(arg0_, arg1);
    *(void**)(arg0 + 4) = lbl_1_data_3478C;
    *(void**)(arg0 + 0x18AC) = 0;
    *(void**)(arg0 + 0x18B0) = 0;
    *(u8*)(arg0 + 0x18B4) = 0;
    return arg0_;
}

extern "C" void* fn_1_23EA8C(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 4) = lbl_1_data_3478C;
        *(void**)(arg0 + 0x18AC) = 0;
        *(void**)(arg0 + 0x18B0) = 0;
        *(u8*)(arg0 + 0x18B4) = 0;
        fn_1_23E048(arg0_, 0);
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" void fn_1_23EAFC() {
    fn_801DFF20((void*)fn_1_23E3A4, (void*)fn_1_23E3E0, 0);
    fn_801A5D0C(0);
    fn_801A5674(0);
    fn_801A588C((void*)fn_1_23E708, 0);
    fn_801A5DF0(0x4100, 0x2000, 2);
    fn_801982A4();
    char bufA[0x20];
    memset(bufA, 0, 0x20);
    *(f32*)(bufA + 0) = lbl_1_rodata_17B48;
    *(s32*)(bufA + 4) = 1;
    *(s32*)(bufA + 8) = 1;
    *(s32*)(bufA + 0xC) = 0;
    fn_801E2BDC(bufA, 1);
}

extern "C" s32 fn_1_23EB9C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (*lbl_1_bss_65944 != 0) {
        ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0xC / 4](arg0_);
    }
    fn_1_13A2DC(arg0 + 8, 0x80, lbl_1_data_34760, (void*)arg1);
    u8 opened = ((u8 (**)(void*, void*))((char*)*(void**)(arg0 + 4)))[0x2C / 4](
        arg0_, arg0 + 8);
    if (opened == 0) {
        return 0;
    }
    char bufB[0x30];
    memset(bufB, 0, 0x30);
    *(s32*)(bufB + 0) = 1;
    *(s32*)(bufB + 4) = 0x7A1200;
    *(s32*)(bufB + 8) = *(s32*)(arg0 + 0x90);
    *(s32*)(bufB + 0xC) = *(s32*)(arg0 + 0x94);
    *(s32*)(bufB + 0x10) = 3;
    *(s32*)(bufB + 0x14) = 3;
    s32 work = mwPlyCalcWorkCprmSfd(bufB, *(s32*)(arg0 + 0x94));
    *(s32*)(bufB + 0x1C) = work;
    s32 pool = fn_1_23E3A4(0, work);
    *(s32*)(bufB + 0x18) = pool;
    lbl_1_bss_65938 = pool;
    void* single = fn_801E05B8(bufB);
    *lbl_1_bss_65944 = single;
    ((void (**)(void*, void*))*(void**)single)[0x18 / 4](single, arg0 + 8);
    void* srcObj = *(void**)((char*)lbl_1_bss_43CDC + 0x2E8);
    f32 var_f1;
    if (srcObj != 0) {
        var_f1 = *(f32*)((char*)srcObj + 0x1C);
    } else {
        var_f1 = lbl_1_rodata_17B4C;
    }
    void* singleObj = *(void**)*lbl_1_bss_65944;
    if (var_f1 < lbl_1_rodata_17B50) {
        ((void (**)(void*, s32, void*))*(void**)singleObj)[0x2C / 4](
            *lbl_1_bss_65944, -0x3C0, singleObj);
    } else {
        f32 scaled = lbl_1_rodata_17B54 * (f32)fn_80082228();
        ((void (**)(void*, s32, void*))*(void**)singleObj)[0x2C / 4](
            *lbl_1_bss_65944, (s32)scaled, singleObj);
    }
    fn_1_23EE14(arg0_);
    ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0xC / 4](arg0_);
    return 1;
}

extern "C" s32 fn_1_23ED74(void* arg0_) {
    char* arg0 = (char*)arg0_;
    ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0x40 / 4](arg0_);
    void* obj = *(void**)*lbl_1_bss_65944;
    ((void (**)(void*, void*))*(void**)obj)[0x14 / 4](
        *lbl_1_bss_65944, obj);
    *lbl_1_bss_65944 = 0;
    fn_1_23E3E0(0, lbl_1_bss_65938, (void*)&lbl_1_bss_65944);
    lbl_1_bss_65938 = 0;
    return 1;
}
