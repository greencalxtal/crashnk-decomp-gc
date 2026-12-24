// main_rel unit .text 0x3AD2C-0x3AE28
// Front end: menu screen object destructor and its exit hook.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef signed short s16;

extern "C" {
extern void* lbl_1_bss_4F1B0;
extern void* lbl_1_bss_43CDC;
extern u8* lbl_1_bss_28B0;
void fn_1_4AACC(void);
void fn_1_1C6608(void* obj);
void fn_1_3ACBC(void);
void fn_1_1B1AB0(s32 a, s32 b);
void fn_1_1AFB3C(void);
void fn_1_1D1818(void);
void fn_1_1CEFBC(void);
void* fn_1_1C4D6C(void);
void fn_1_1BBBE8(void* obj);
void fn_1_1BC1E8(void* obj);
void fn_1_103B9C(void* obj);
void fn_1_103140(void* obj);
void fn_80006E00(void* p);
void fn_1_47710(void);
void fn_1_48BC4(u8 arg);
void fn_1_135E5C(void);
}

extern "C" void* fn_1_3AD2C(void* self, s16 flag) {
    if (self != 0) {
        fn_1_4AACC();
        fn_1_1C6608(lbl_1_bss_4F1B0);
        fn_1_3ACBC();
        fn_1_1B1AB0(0, 1);
        fn_1_1AFB3C();
        fn_1_1D1818();
        fn_1_1CEFBC();
        fn_1_1BBBE8(fn_1_1C4D6C());
        fn_1_1B1AB0(0, 0);
        fn_1_103B9C(lbl_1_bss_43CDC);
        fn_1_103140(lbl_1_bss_43CDC);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_3ADDC(void) {
    if (lbl_1_bss_28B0[0x74] == 0) {
        fn_1_47710();
        fn_1_48BC4(1);
        fn_1_135E5C();
        fn_1_1BC1E8(fn_1_1C4D6C());
    }
}
