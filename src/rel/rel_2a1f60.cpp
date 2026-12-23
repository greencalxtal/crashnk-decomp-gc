// REL unit .text 0x2A1F60..0x2A3A38 (carved from auto/tu_2a1f60):
// ctor fn_1_2A1F60 / dtor fn_1_2A1FD0 (fn_1_236F64 frees),
// pose builders fn_1_2A2074 (fabs<0.57 branch, fn_290B40/
// fn_2F1488/fn_2F10CC/fn_2F132C), fn_1_2A2698 (fn_1_2A390C +
// per-entry fn_2074), integrators fn_1_2A273C/fn_1_2A2BA4/
// fn_1_2A3320 (frsqrte normalisations), resize fn_1_2A390C.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern float __float_nan;
static inline f32 fabsf(f32 x) { return __fabsf(x); }
extern f32 lbl_1_bss_68B90;
extern f32 lbl_1_data_37A20;


extern "C" {
void * fn_1_2A1F60(void *arg0);
void * fn_1_2A1FD0(void *arg0, s16 arg1);
void fn_1_2A2074(void *arg0, void *arg1);
void fn_1_2A2698(void *arg0, void *arg1);
void fn_1_2A273C(void *arg0, void *arg1, f32 *arg2, s32 arg3, f32 *arg4, f32 *arg5, f32 farg0, f32 farg1, f32 farg2);
void fn_1_2A2BA4(void *arg0, void *arg1, f32 *arg2, s32 arg3, f32 *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void fn_1_2A3320(void *arg0, void *arg1, void *arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 arg_sp24, f32 arg_sp28);
void fn_1_2A390C(void *arg0, u32 arg1);
void* fn_1_236D64(u32 arg0, int align);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_2396A0(void* dst, void* src, s32 size);
s32 fn_1_290B40(f32 *, void *, void *, f32 *);
s32 fn_1_2A39D8(void *, s32);
void *fn_1_2A3A38(void *arg0, void *arg1, void *arg2);
s32 fn_1_2A3B90(void *, s32, s32, f32 *);
s32 fn_1_2A4A60();
s32 fn_1_2A4ABC(void *, s32);
s32 fn_1_2A5008(void *, void *);
s32 fn_1_2F10CC(void *);
s32 fn_1_2F132C(s32 *, void *);
s32 fn_1_2F1488(f32 *, f32 *, f32 *);

void * fn_1_2A1F60(void *arg0) {
    void *temp_r3;

    fn_1_2A4A60();
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37A20;
    *(f32*)((char*)(arg0)  + 0x2c) = 0.1f;
    temp_r3 = fn_1_236D64(0xC, 0xE);
    if (temp_r3 != NULL) {
        *(u32*)((char*)(temp_r3)  + 0x0) = 0;
        *(u32*)((char*)(temp_r3)  + 0x4) = 0;
        *(u32*)((char*)(temp_r3)  + 0x8) = 0;
    }
    *(void**)((char*)(arg0)  + 0x30) = temp_r3;
    return arg0;
}
void * fn_1_2A1FD0(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;
    void *temp_r31;

    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37A20;
        temp_r31 = *(void **)((char*)(arg0)  + 0x30);
        temp_cr0_eq = temp_r31 == NULL;
        if (temp_cr0_eq == 0) {
            if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
                fn_1_2A39D8(temp_r31, 0);
            }
            fn_1_236F64(temp_r31, 0xC, 0xE);
        }
        fn_1_2A4ABC((void*)(arg0), 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}
void fn_1_2A2074(void *arg0, void *arg1) {
    f32 _spbuf32[149];
    f32 *temp_r31;
    f32 *var_r5;
    f32 temp_f0;
    f32 temp_f1_4;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f4;
    f32 var_f5;
    f32 var_f5_2;
    f32 var_f6;
    f32 var_f6_2;
    f32 var_f7;
    f32 var_f8;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    s32 temp_cr0_lt;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r27;
    void *temp_r30;

    temp_f5 = *(f32*)((char*)(arg0)  + 0x10);
    temp_r31 = (f32 *)((char *)arg1 + 0x60);
    temp_f4 = *(f32*)((char*)(arg0)  + 0x14);
    temp_f3 = *(f32*)((char*)(arg0)  + 0x18);
    temp_cr0_lt = (f32) fabsf(temp_f5) < 0.57f;
    *(f32*)((char*)(arg1)  + 0x68) = temp_f5;
    *(f32*)((char*)(arg1)  + 0x78) = temp_f4;
    *(f32*)((char*)(arg1)  + 0x88) = temp_f3;
    if (temp_cr0_lt != 0) {
        var_r5 = &*( f32 *)((char*)_spbuf32 + 32);
        temp_f6 = temp_f5 * 0.0f;
        *( f32 *)((char*)_spbuf32 + 40) = -((temp_f4 * 1.0f) - temp_f6);
        *( f32 *)((char*)_spbuf32 + 32) = (temp_f4 * 0.0f) - (temp_f3 * 0.0f);
        *( f32 *)((char*)_spbuf32 + 36) = (temp_f3 * 1.0f) - temp_f6;
    } else {
        var_r5 = &*( f32 *)((char*)_spbuf32 + 16);
        temp_f6_2 = temp_f4 * 0.0f;
        *( f32 *)((char*)_spbuf32 + 24) = (temp_f5 * 1.0f) - temp_f6_2;
        *( f32 *)((char*)_spbuf32 + 16) = -((temp_f3 * 1.0f) - temp_f6_2);
        *( f32 *)((char*)_spbuf32 + 20) = (temp_f3 * 0.0f) - (temp_f5 * 0.0f);
    }
    var_f6 = *(f32*)((char*)(var_r5)  + 0x4);
    var_f5 = *(f32*)((char*)(var_r5)  + 0x0);
    var_f7 = *(f32*)((char*)(var_r5)  + 0x8);
    var_f4 = (var_f7 * var_f7) + ((var_f5 * var_f5) + (var_f6 * var_f6));
    if (var_f4 > 0.0f) {
        temp_f1 = __frsqrte(var_f4);
        temp_f1_2 = 0.5 * temp_f1 * -(((f64) var_f4 * (temp_f1 * temp_f1)) - 3.0);
        temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
        var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0)));
    } else if (var_f4 < 0.0f) {
        var_f4 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 4) = var_f4;
        temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7F800000;
        switch (temp_r3) {                          /* switch 1; irregular */
        case 0x7F800000:                            /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:                                   /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:                                    /* switch 1 */
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f4 = __float_nan;
        }
    }
    if (var_f4 != 0.0f) {
        temp_f0 = 1.0f / var_f4;
        var_f5 *= temp_f0;
        var_f6 *= temp_f0;
        var_f7 *= temp_f0;
    }
    temp_f9 = *(f32*)((char*)(arg0)  + 0x18);
    temp_f4_2 = *(f32*)((char*)(arg0)  + 0x10);
    temp_f8 = *(f32*)((char*)(arg0)  + 0x14);
    *(f32*)((char*)(temp_r31)  + 0x4) = var_f5;
    var_f0 = (var_f7 * temp_f4_2) - (var_f5 * temp_f9);
    *(f32*)((char*)(temp_r31)  + 0x14) = var_f6;
    var_f6_2 = (var_f6 * temp_f9) - (var_f7 * temp_f8);
    var_f8 = (var_f5 * temp_f8) - (var_f6 * temp_f4_2);
    *(f32*)((char*)(temp_r31)  + 0x24) = var_f7;
    var_f5_2 = (var_f8 * var_f8) + ((var_f6_2 * var_f6_2) + (var_f0 * var_f0));
    if (var_f5_2 > 0.0f) {
        temp_f2 = __frsqrte(var_f5_2);
        temp_f2_2 = 0.5 * temp_f2 * -(((f64) var_f5_2 * (temp_f2 * temp_f2)) - 3.0);
        temp_f2_3 = 0.5 * temp_f2_2 * -(((f64) var_f5_2 * (temp_f2_2 * temp_f2_2)) - 3.0);
        var_f5_2 = (f32) ((f64) var_f5_2 * (0.5 * temp_f2_3 * -(((f64) var_f5_2 * (temp_f2_3 * temp_f2_3)) - 3.0)));
    } else if (var_f5_2 < 0.0f) {
        var_f5_2 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 0) = var_f5_2;
        temp_r3_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
        switch (temp_r3_2) {                        /* switch 2; irregular */
        case 0x7F800000:                            /* switch 2 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 2;
            }
            break;
        case 0x0:                                   /* switch 2 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                var_r0_2 = 5;
            } else {
                var_r0_2 = 3;
            }
            break;
        default:                                    /* switch 2 */
            var_r0_2 = 4;
            break;
        }
        if (var_r0_2 == 1) {
            var_f5_2 = __float_nan;
        }
    }
    if (var_f5_2 != 0.0f) {
        temp_f1_4 = 1.0f / var_f5_2;
        var_f6_2 *= temp_f1_4;
        var_f0 *= temp_f1_4;
        var_f8 *= temp_f1_4;
    }
    *(f32*)((char*)(arg1)  + 0x60) = var_f6_2;
    *(f32*)((char*)(temp_r31)  + 0x10) = var_f0;
    *(f32*)((char*)(temp_r31)  + 0x20) = var_f8;
    temp_r27 = *(void **)((char*)(*(void**)((char*)(arg0) + 0x8)) + 0x18);
    temp_r30 = *(void **)((char*)(*(void**)((char*)(arg0) + 0xc)) + 0x18);
    temp_r0 = *(u8*)((char*)(temp_r27)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        *( f32 *)((char*)_spbuf32 + 96) = *(f32*)((char*)(arg1)  + 0x60);
        *( f32 *)((char*)_spbuf32 + 100) = *(f32*)((char*)(temp_r31)  + 0x10);
        *( f32 *)((char*)_spbuf32 + 104) = *(f32*)((char*)(temp_r31)  + 0x20);
        *( f32 *)((char*)_spbuf32 + 112) = *(f32*)((char*)(temp_r31)  + 0x4);
        *( f32 *)((char*)_spbuf32 + 116) = *(f32*)((char*)(temp_r31)  + 0x14);
        *( f32 *)((char*)_spbuf32 + 120) = *(f32*)((char*)(temp_r31)  + 0x24);
        *( f32 *)((char*)_spbuf32 + 128) = *(f32*)((char*)(temp_r31)  + 0x8);
        *( f32 *)((char*)_spbuf32 + 132) = *(f32*)((char*)(temp_r31)  + 0x18);
        *( f32 *)((char*)_spbuf32 + 136) = *(f32*)((char*)(temp_r31)  + 0x28);
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 384), &*( f32 *)((char*)_spbuf32 + 96), 0x30);
        fn_1_290B40(&*( f32 *)((char*)_spbuf32 + 432), temp_r27, (void *)((char*)arg0 + 0x20), temp_r31);
        fn_1_2F1488(&*( f32 *)((char*)_spbuf32 + 480), temp_r31, &*( f32 *)((char*)_spbuf32 + 432));
        fn_1_2F1488(&*( f32 *)((char*)_spbuf32 + 528), &*( f32 *)((char*)_spbuf32 + 480), &*( f32 *)((char*)_spbuf32 + 384));
        *(f32*)((char*)(arg1)  + 0x0) = *( f32 *)((char*)_spbuf32 + 528);
        *(f32*)((char*)(arg1)  + 0x4) = *(f32 *)((char *)_spbuf32 + 532);
        *(f32*)((char*)(arg1)  + 0x8) = *(f32 *)((char *)_spbuf32 + 536);
        *(u32*)((char*)(arg1)  + 0xc) = *(u32 *)((char *)_spbuf32 + 540);
        *(f32*)((char*)(arg1)  + 0x10) = *(f32 *)((char *)_spbuf32 + 544);
        *(f32*)((char*)(arg1)  + 0x14) = *(f32 *)((char *)_spbuf32 + 548);
        *(f32*)((char*)(arg1)  + 0x18) = *(f32 *)((char *)_spbuf32 + 552);
        *(u32*)((char*)(arg1)  + 0x1c) = *(u32 *)((char *)_spbuf32 + 556);
        *(f32*)((char*)(arg1)  + 0x20) = *(f32 *)((char *)_spbuf32 + 560);
        *(f32*)((char*)(arg1)  + 0x24) = *(f32 *)((char *)_spbuf32 + 564);
        *(f32*)((char*)(arg1)  + 0x28) = *(f32 *)((char *)_spbuf32 + 568);
        *(u32*)((char*)(arg1)  + 0x2c) = *(u32 *)((char *)_spbuf32 + 572);
    } else {
        fn_1_2F10CC(arg1);
    }
    temp_r0_2 = *(u8*)((char*)(temp_r30)  + 0x18);
    if ((((s32) ((temp_r0_2 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_2 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        *( f32 *)((char*)_spbuf32 + 48) = *(f32*)((char*)(arg1)  + 0x60);
        *( f32 *)((char*)_spbuf32 + 52) = *(f32*)((char*)(temp_r31)  + 0x10);
        *( f32 *)((char*)_spbuf32 + 56) = *(f32*)((char*)(temp_r31)  + 0x20);
        *( f32 *)((char*)_spbuf32 + 64) = *(f32*)((char*)(temp_r31)  + 0x4);
        *( f32 *)((char*)_spbuf32 + 68) = *(f32*)((char*)(temp_r31)  + 0x14);
        *( f32 *)((char*)_spbuf32 + 72) = *(f32*)((char*)(temp_r31)  + 0x24);
        *( f32 *)((char*)_spbuf32 + 80) = *(f32*)((char*)(temp_r31)  + 0x8);
        *( f32 *)((char*)_spbuf32 + 84) = *(f32*)((char*)(temp_r31)  + 0x18);
        *( f32 *)((char*)_spbuf32 + 88) = *(f32*)((char*)(temp_r31)  + 0x28);
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 192), &*( f32 *)((char*)_spbuf32 + 48), 0x30);
        fn_1_290B40(&*( f32 *)((char*)_spbuf32 + 240), temp_r30, (void *)((char*)arg0 + 0x20), temp_r31);
        fn_1_2F1488(&*( f32 *)((char*)_spbuf32 + 288), temp_r31, &*( f32 *)((char*)_spbuf32 + 240));
        fn_1_2F1488(&*( f32 *)((char*)_spbuf32 + 336), &*( f32 *)((char*)_spbuf32 + 288), &*( f32 *)((char*)_spbuf32 + 192));
        *(f32*)((char*)(arg1)  + 0x0) = (f32) (*(f32 *)((char *)(arg1)  + 0x0) + *( f32 *)((char*)_spbuf32 + 336));
        *(f32*)((char*)(arg1)  + 0x4) = (f32) (*(f32 *)((char *)(arg1)  + 0x4) + *(f32 *)((char *)_spbuf32 + 340));
        *(f32*)((char*)(arg1)  + 0x8) = (f32) (*(f32 *)((char *)(arg1)  + 0x8) + *(f32 *)((char *)_spbuf32 + 344));
        *(f32*)((char*)(arg1)  + 0x10) = (f32) (*(f32 *)((char *)(arg1)  + 0x10) + *(f32 *)((char *)_spbuf32 + 352));
        *(f32*)((char*)(arg1)  + 0x14) = (f32) (*(f32 *)((char *)(arg1)  + 0x14) + *(f32 *)((char *)_spbuf32 + 356));
        *(f32*)((char*)(arg1)  + 0x18) = (f32) (*(f32 *)((char *)(arg1)  + 0x18) + *(f32 *)((char *)_spbuf32 + 360));
        *(f32*)((char*)(arg1)  + 0x20) = (f32) (*(f32 *)((char *)(arg1)  + 0x20) + *(f32 *)((char *)_spbuf32 + 368));
        *(f32*)((char*)(arg1)  + 0x24) = (f32) (*(f32 *)((char *)(arg1)  + 0x24) + *(f32 *)((char *)_spbuf32 + 372));
        *(f32*)((char*)(arg1)  + 0x28) = (f32) (*(f32 *)((char *)(arg1)  + 0x28) + *(f32 *)((char *)_spbuf32 + 376));
    }
    fn_1_2F132C(&*( s32 *)((char*)_spbuf32 + 144), arg1);
    *(u32*)((char*)(arg1)  + 0x30) = *( s32 *)((char*)_spbuf32 + 144);
    *(u32*)((char*)(arg1)  + 0x34) = *(u32 *)((char *)_spbuf32 + 148);
    *(u32*)((char*)(arg1)  + 0x38) = *(u32 *)((char *)_spbuf32 + 152);
    *(u32*)((char*)(arg1)  + 0x3c) = *(u32 *)((char *)_spbuf32 + 156);
    *(u32*)((char*)(arg1)  + 0x40) = *(u32 *)((char *)_spbuf32 + 160);
    *(u32*)((char*)(arg1)  + 0x44) = *(u32 *)((char *)_spbuf32 + 164);
    *(u32*)((char*)(arg1)  + 0x48) = *(u32 *)((char *)_spbuf32 + 168);
    *(u32*)((char*)(arg1)  + 0x4c) = *(u32 *)((char *)_spbuf32 + 172);
    *(u32*)((char*)(arg1)  + 0x50) = *(u32 *)((char *)_spbuf32 + 176);
    *(u32*)((char*)(arg1)  + 0x54) = *(u32 *)((char *)_spbuf32 + 180);
    *(u32*)((char*)(arg1)  + 0x58) = *(u32 *)((char *)_spbuf32 + 184);
    *(u32*)((char*)(arg1)  + 0x5c) = *(u32 *)((char *)_spbuf32 + 188);
}
void fn_1_2A2698(void *arg0, void *arg1) {
    s32 var_r28;
    s32 var_r31;
    void *temp_r30;
    void *temp_r29;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r27;

    temp_r3 = *(void **)((char*)(arg1)  + 0x8);
    if (temp_r3 != (void *)((char *)temp_r3 + (*(u32 *)((char *)arg1 + 0x4) << 7))) {
        temp_r29 = *(void **)((char*)(arg0)  + 0x30);
        fn_1_2A390C(temp_r29, *(u32 *)((char *)arg1 + 0x4));
        var_r28 = 0;
        temp_r3_2 = *(void **)((char*)(arg1)  + 0x8);
        var_r31 = 0;
        var_r27 = temp_r3_2;
        temp_r30 = (void *)((char *)temp_r3_2 + (*(u32 *)((char *)arg1 + 0x4) << 7));
loop_3:
        if (var_r27 != temp_r30) {
            fn_1_2A2074(var_r27, (void *)((char *)(*(void **)((char *)temp_r29 + 0x8)) + var_r31));
            *(u32*)((char*)(var_r27)  + 0x70) = var_r28;
            var_r27 = (void *)((char*)(void *)((char*)var_r27 + 0x80));
            var_r28 += 1;
            var_r31 += 0x90;
            goto loop_3;
        }
        fn_1_2A5008(arg0, arg1);
    }
}
void fn_1_2A273C(void *arg0, void *arg1, f32 *arg2, s32 arg3, f32 *arg4, f32 *arg5, f32 farg0, f32 farg1, f32 farg2) {
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_5;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f22_4;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f10;
    f32 var_f11;
    f32 var_f12;
    f32 var_f13;
    f32 var_f22;
    f32 var_f27;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f24;
    f64 temp_f24_2;
    f64 temp_f24_3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r9;

    var_f27 = *(f32*)((char*)(arg2)  + 0x8);
    var_r9 = 0;
    var_f12 = 0.0f;
    temp_f26 = (farg1 - var_f27) / (f32) arg3;
    temp_f4 = *(f32*)((char*)(arg0)  + 0x0);
    temp_f5 = *(f32*)((char*)(arg0)  + 0x10);
    temp_f6 = *(f32*)((char*)(arg0)  + 0x4);
    var_f11 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f30 = *(f32*)((char*)(arg0)  + 0x28) * 1.0f;
    temp_f7 = *(f32*)((char*)(arg0)  + 0x14);
    temp_f28 = *(f32*)((char*)(arg0)  + 0x24) * 1.0f;
    temp_f8 = *(f32*)((char*)(arg0)  + 0x8);
    temp_f29 = *(f32*)((char*)(arg0)  + 0x20) * 1.0f;
    temp_f9 = *(f32*)((char*)(arg0)  + 0x18);
    temp_f31 = -farg0;
    var_f10 = *(f32*)((char*)(arg2)  + 0x0);
    var_ctr = arg3;
    if (arg3 > 0) {
loop_1:
        var_f13 = (var_f10 * var_f10) + (var_f11 * var_f11);
        if (var_f13 > 0.0f) {
            temp_f24 = __frsqrte(var_f13);
            temp_f24_2 = 0.5 * temp_f24 * -(((f64) var_f13 * (temp_f24 * temp_f24)) - 3.0);
            temp_f24_3 = 0.5 * temp_f24_2 * -(((f64) var_f13 * (temp_f24_2 * temp_f24_2)) - 3.0);
            var_f13 = (f32) ((f64) var_f13 * (0.5 * temp_f24_3 * -(((f64) var_f13 * (temp_f24_3 * temp_f24_3)) - 3.0)));
        } else if (var_f13 < 0.0f) {
            var_f13 = __float_nan;
        } else {
            spC = var_f13;
            temp_r3 = *( s32* )&spC & 0x7F800000;
            switch (temp_r3) {                      /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if (*( s32* )&spC & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if (*( s32* )&spC & 0x7FFFFF) {
                    var_r0 = 5;
                } else {
                    var_r0 = 3;
                }
                break;
            default:                                /* switch 1 */
                var_r0 = 4;
                break;
            }
            if (var_r0 == 1) {
                var_f13 = __float_nan;
            }
        }
        if (!(var_f13 < farg2)) {
            var_r9 += 1;
            temp_f25 = (temp_f31 * var_f11) / var_f13;
            temp_f22 = (temp_f31 * var_f10) / var_f13;
            temp_f22_2 = temp_f26 / (temp_f30 + ((temp_f8 * temp_f22) + (temp_f9 * temp_f25)));
            var_f12 += temp_f22_2 * var_f27;
            var_f10 += temp_f22_2 * (temp_f29 + ((temp_f4 * temp_f22) + (temp_f5 * temp_f25)));
            var_f11 += temp_f22_2 * (temp_f28 + ((temp_f6 * temp_f22) + (temp_f7 * temp_f25)));
            var_f27 += temp_f26;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    if (var_r9 != arg3) {
        temp_f0 = *(f32*)((char*)(arg1)  + 0x24);
        temp_f3 = *(f32*)((char*)(arg1)  + 0x20);
        temp_f22_3 = *(f32*)((char*)(arg1)  + 0x28);
        temp_f13 = farg0 * temp_f22_3;
        0.0f;
        if (((temp_f3 * temp_f3) + (temp_f0 * temp_f0)) == (temp_f13 * temp_f13)) {
            temp_f1 = var_f27 * var_f27;
            var_f11 = 0.0f;
            var_f27 = farg1;
            var_f10 = 0.0f;
            var_f12 += ((farg1 * farg1) - temp_f1) * (0.5f * temp_f22_3);
        } else {
            var_f22 = (var_f10 * var_f10) + (var_f11 * var_f11);
            if (var_f22 > 0.0f) {
                temp_f1_2 = __frsqrte(var_f22);
                temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f22 * (temp_f1_2 * temp_f1_2)) - 3.0);
                temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f22 * (temp_f1_3 * temp_f1_3)) - 3.0);
                var_f22 = (f32) ((f64) var_f22 * (0.5 * temp_f1_4 * -(((f64) var_f22 * (temp_f1_4 * temp_f1_4)) - 3.0)));
            } else if (var_f22 < 0.0f) {
                var_f22 = __float_nan;
            } else {
                sp8 = var_f22;
                temp_r3_2 = *( s32* )&sp8 & 0x7F800000;
                switch (temp_r3_2) {                /* switch 2; irregular */
                case 0x7F800000:                    /* switch 2 */
                    if (*( s32* )&sp8 & 0x7FFFFF) {
                        var_r0_2 = 1;
                    } else {
                        var_r0_2 = 2;
                    }
                    break;
                case 0x0:                           /* switch 2 */
                    if (*( s32* )&sp8 & 0x7FFFFF) {
                        var_r0_2 = 5;
                    } else {
                        var_r0_2 = 3;
                    }
                    break;
                default:                            /* switch 2 */
                    var_r0_2 = 4;
                    break;
                }
                if (var_r0_2 == 1) {
                    var_f22 = __float_nan;
                }
            }
            if (var_f22 == 0.0f) {
                var_f22 = 1.0f;
            }
            temp_f3_2 = (temp_f31 * var_f11) / var_f22;
            temp_f22_4 = (temp_f31 * var_f10) / var_f22;
            temp_f5_2 = temp_f30 + ((temp_f8 * temp_f22_4) + (temp_f9 * temp_f3_2));
            temp_f6_2 = farg1 - var_f27;
            temp_f3_3 = (temp_f28 + ((temp_f6 * temp_f22_4) + (temp_f7 * temp_f3_2))) / temp_f5_2;
            temp_f1_5 = (farg1 * farg1) - (var_f27 * var_f27);
            temp_f0_2 = 2.0f * temp_f5_2;
            var_f27 = farg1;
            var_f10 += temp_f6_2 * ((temp_f29 + ((temp_f4 * temp_f22_4) + (temp_f5 * temp_f3_2))) / temp_f5_2);
            var_f11 += temp_f6_2 * temp_f3_3;
            var_f12 += temp_f1_5 / temp_f0_2;
        }
    }
    *(f32*)((char*)(arg4)  + 0x0) = var_f10;
    *(f32*)((char*)(arg4)  + 0x4) = var_f11;
    *(f32*)((char*)(arg4)  + 0x8) = var_f27;
    *arg5 = var_f12;
}
void fn_1_2A2BA4(void *arg0, void *arg1, f32 *arg2, s32 arg3, f32 *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 _spbuf32[53];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f14;
    f32 temp_f15;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_6;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_5;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f12;
    f32 var_f16;
    f32 var_f17;
    f32 var_f18;
    f32 var_f29;
    f32 var_f9;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f4_3;
    f64 temp_f4_4;
    f64 temp_f4_5;
    f64 temp_f6_2;
    f64 temp_f6_3;
    f64 temp_f6_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r31;

    *( f32 *)((char*)_spbuf32 + 132) = arg3 ^ 0x80000000;
    var_f29 = farg1;
    *( f32 *)((char*)_spbuf32 + 4) = farg2;
    *( s32 *)((char*)_spbuf32 + 128) = 0x43300000;
    var_f18 = *(f32*)((char*)(arg2)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 0) = farg0;
    var_r31 = 0;
    *( f32 *)((char*)_spbuf32 + 8) = farg3;
    var_f17 = *(f32*)((char*)(arg2)  + 0x4);
    var_f16 = *(f32*)((char*)(arg2)  + 0x8);
    temp_f30 = (*( f32 *)((char*)_spbuf32 + 4) - farg1) / (f32) arg3;
    temp_f20 = *(f32*)((char*)(arg0)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 136) = *(f32*)((char*)(arg2)  + 0xc);
    temp_f21 = *(f32*)((char*)(arg0)  + 0x4);
    temp_f31 = -*( f32 *)((char*)_spbuf32 + 0);
    temp_f22 = *(f32*)((char*)(arg0)  + 0x8);
    temp_f23 = *(f32*)((char*)(arg0)  + 0x10);
    temp_f24 = *(f32*)((char*)(arg0)  + 0x14);
    temp_f25 = *(f32*)((char*)(arg0)  + 0x18);
    temp_f26 = *(f32*)((char*)(arg0)  + 0x20);
    temp_f27 = *(f32*)((char*)(arg0)  + 0x24);
    *( f64 *)((char*)_spbuf32 + 144) = (f64) *(f64*)((char*)(arg0)  + 0x28);
loop_20:
    if (var_r31 < arg3) {
        var_f0 = (var_f18 * var_f18) + (var_f17 * var_f17);
        if (var_f0 > 0.0f) {
            temp_f2 = __frsqrte(var_f0);
            temp_f2_2 = 0.5 * temp_f2 * -(((f64) var_f0 * (temp_f2 * temp_f2)) - 3.0);
            temp_f2_3 = 0.5 * temp_f2_2 * -(((f64) var_f0 * (temp_f2_2 * temp_f2_2)) - 3.0);
            var_f0 = (f32) ((f64) var_f0 * (0.5 * temp_f2_3 * -(((f64) var_f0 * (temp_f2_3 * temp_f2_3)) - 3.0)));
        } else if (var_f0 < 0.0f) {
            var_f0 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 16) = var_f0;
            temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 16) & 0x7F800000;
            switch (temp_r3) {                      /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 16) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 16) & 0x7FFFFF) {
                    var_r0 = 5;
                } else {
                    var_r0 = 3;
                }
                break;
            default:                                /* switch 1 */
                var_r0 = 4;
                break;
            }
            if (var_r0 == 1) {
                var_f0 = __float_nan;
            }
        }
        if (!(var_f0 < *( f32 *)((char*)_spbuf32 + 8))) {
            temp_f9 = temp_f30 / var_f16;
            temp_f8 = temp_f31 * var_f18;
            temp_f7 = temp_f31 * var_f17;
            *( f32 *)((char*)_spbuf32 + 40) = temp_f22 * temp_f9;
            temp_f6 = temp_f23 * temp_f9;
            temp_f5 = temp_f24 * temp_f9;
            *( f32 *)((char*)_spbuf32 + 32) = temp_f20 * temp_f9;
            temp_f4 = temp_f25 * temp_f9;
            *( f32 *)((char*)_spbuf32 + 36) = temp_f21 * temp_f9;
            temp_f3 = temp_f26 * temp_f9;
            temp_f2_4 = temp_f27 * temp_f9;
            temp_f1 = (f32) *( f64 *)((char*)_spbuf32 + 144) * temp_f9;
            *( f32 *)((char*)_spbuf32 + 48) = temp_f6;
            temp_f15 = temp_f8 / var_f0;
            *( f32 *)((char*)_spbuf32 + 52) = temp_f5;
            *( f32 *)((char*)_spbuf32 + 56) = temp_f4;
            *( f32 *)((char*)_spbuf32 + 64) = temp_f3;
            *( f32 *)((char*)_spbuf32 + 68) = temp_f2_4;
            *( f32 *)((char*)_spbuf32 + 72) = temp_f1;
            temp_f14 = temp_f7 / var_f0;
            fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 80), &*( f32 *)((char*)_spbuf32 + 32), 0x30);
            var_f29 += temp_f30;
            var_r31 += 1;
            var_f18 += (*(f32 *)((char *)_spbuf32 + 112) * 1.0f) + ((*( f32 *)((char*)_spbuf32 + 80) * temp_f15) + (*(f32 *)((char *)_spbuf32 + 96) * temp_f14));
            var_f17 += (*(f32 *)((char *)_spbuf32 + 116) * 1.0f) + ((*(f32 *)((char *)_spbuf32 + 84) * temp_f15) + (*(f32 *)((char *)_spbuf32 + 100) * temp_f14));
            var_f16 += (*(f32 *)((char *)_spbuf32 + 120) * 1.0f) + ((*(f32 *)((char *)_spbuf32 + 88) * temp_f15) + (*(f32 *)((char *)_spbuf32 + 104) * temp_f14));
            goto loop_20;
        }
    }
    if (var_r31 != arg3) {
        temp_f0 = *(f32*)((char*)(arg1)  + 0x20);
        temp_f1_2 = *(f32*)((char*)(arg1)  + 0x24);
        temp_f3_2 = *(f32*)((char*)(arg1)  + 0x28);
        temp_f0_2 = *( f32 *)((char*)_spbuf32 + 0) * temp_f3_2;
        0.0f;
        if (((temp_f0 * temp_f0) + (temp_f1_2 * temp_f1_2)) == (temp_f0_2 * temp_f0_2)) {
            var_f17 = 0.0f;
            var_f18 = 0.0f;
            temp_f4_2 = ((*( f32 *)((char*)_spbuf32 + 4) - var_f29) * (2.0f / temp_f3_2)) + (var_f16 * var_f16);
            if (temp_f4_2 > 0.0f) {
                temp_f1_3 = __frsqrte(temp_f4_2);
                temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) temp_f4_2 * (temp_f1_3 * temp_f1_3)) - 3.0);
                temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) temp_f4_2 * (temp_f1_4 * temp_f1_4)) - 3.0);
                var_f16 = (f32) ((f64) temp_f4_2 * (0.5 * temp_f1_5 * -(((f64) temp_f4_2 * (temp_f1_5 * temp_f1_5)) - 3.0)));
            } else if (temp_f4_2 < 0.0f) {
                var_f16 = __float_nan;
            } else {
                *( f32 *)((char*)_spbuf32 + 24) = temp_f4_2;
                temp_r3_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 24) & 0x7F800000;
                switch (temp_r3_2) {                /* switch 2; irregular */
                case 0x7F800000:                    /* switch 2 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 24) & 0x7FFFFF) {
                        var_r0_2 = 1;
                    } else {
                        var_r0_2 = 2;
                    }
                    break;
                case 0x0:                           /* switch 2 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 24) & 0x7FFFFF) {
                        var_r0_2 = 5;
                    } else {
                        var_r0_2 = 3;
                    }
                    break;
                default:                            /* switch 2 */
                    var_r0_2 = 4;
                    break;
                }
                if (var_r0_2 == 1) {
                    var_f16 = __float_nan;
                } else {
                    var_f16 = temp_f4_2;
                }
            }
        } else {
            var_f12 = (var_f18 * var_f18) + (var_f17 * var_f17);
            if (var_f12 > 0.0f) {
                temp_f6_2 = __frsqrte(var_f12);
                temp_f6_3 = 0.5 * temp_f6_2 * -(((f64) var_f12 * (temp_f6_2 * temp_f6_2)) - 3.0);
                temp_f6_4 = 0.5 * temp_f6_3 * -(((f64) var_f12 * (temp_f6_3 * temp_f6_3)) - 3.0);
                var_f12 = (f32) ((f64) var_f12 * (0.5 * temp_f6_4 * -(((f64) var_f12 * (temp_f6_4 * temp_f6_4)) - 3.0)));
            } else if (var_f12 < 0.0f) {
                var_f12 = __float_nan;
            } else {
                *( f32 *)((char*)_spbuf32 + 12) = var_f12;
                temp_r3_3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 12) & 0x7F800000;
                switch (temp_r3_3) {                /* switch 3; irregular */
                case 0x7F800000:                    /* switch 3 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 12) & 0x7FFFFF) {
                        var_r0_3 = 1;
                    } else {
                        var_r0_3 = 2;
                    }
                    break;
                case 0x0:                           /* switch 3 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 12) & 0x7FFFFF) {
                        var_r0_3 = 5;
                    } else {
                        var_r0_3 = 3;
                    }
                    break;
                default:                            /* switch 3 */
                    var_r0_3 = 4;
                    break;
                }
                if (var_r0_3 == 1) {
                    var_f12 = __float_nan;
                }
            }
            temp_f6_5 = (temp_f31 * var_f17) / var_f12;
            temp_f5_2 = (temp_f31 * var_f18) / var_f12;
            temp_f10 = (*(f32*)((char*)(arg0)  + 0x28) * 1.0f) + ((*(f32*)((char*)(arg0)  + 0x8) * temp_f5_2) + (*(f32*)((char*)(arg0)  + 0x18) * temp_f6_5));
            var_f9 = ((*( f32 *)((char*)_spbuf32 + 4) - var_f29) * (2.0f * temp_f10)) + (var_f16 * var_f16);
            if (var_f9 > 0.0f) {
                temp_f4_3 = __frsqrte(var_f9);
                temp_f4_4 = 0.5 * temp_f4_3 * -(((f64) var_f9 * (temp_f4_3 * temp_f4_3)) - 3.0);
                temp_f4_5 = 0.5 * temp_f4_4 * -(((f64) var_f9 * (temp_f4_4 * temp_f4_4)) - 3.0);
                var_f9 = (f32) ((f64) var_f9 * (0.5 * temp_f4_5 * -(((f64) var_f9 * (temp_f4_5 * temp_f4_5)) - 3.0)));
            } else if (var_f9 < 0.0f) {
                var_f9 = __float_nan;
            } else {
                *( f32 *)((char*)_spbuf32 + 20) = var_f9;
                temp_r3_4 = *( s32* )&*( f32 *)((char*)_spbuf32 + 20) & 0x7F800000;
                switch (temp_r3_4) {                /* switch 4; irregular */
                case 0x7F800000:                    /* switch 4 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 20) & 0x7FFFFF) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 2;
                    }
                    break;
                case 0x0:                           /* switch 4 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 20) & 0x7FFFFF) {
                        var_r0_4 = 5;
                    } else {
                        var_r0_4 = 3;
                    }
                    break;
                default:                            /* switch 4 */
                    var_r0_4 = 4;
                    break;
                }
                if (var_r0_4 == 1) {
                    var_f9 = __float_nan;
                }
            }
            temp_f4_6 = var_f9 - var_f16;
            var_f16 = var_f9;
            var_f18 = (temp_f4_6 / temp_f10) * ((*(f32*)((char*)(arg0)  + 0x24) * 1.0f) + ((*(f32*)((char*)(arg0)  + 0x4) * temp_f5_2) + (*(f32*)((char*)(arg0)  + 0x14) * temp_f6_5)));
        }
    }
    *(f32*)((char*)(arg4)  + 0x0) = var_f18;
    *(f32*)((char*)(arg4)  + 0x4) = var_f17;
    *(f32*)((char*)(arg4)  + 0x8) = var_f16;
    *(f32*)((char*)(arg4)  + 0xc) = *( f32 *)((char*)_spbuf32 + 136);
}
void fn_1_2A3320(void *arg0, void *arg1, void *arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 arg_sp24, f32 arg_sp28) {
    f32 _spbuf32[28];
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 var_f2;
    f32 var_f30;
    f32 var_f4;
    f32 var_f6;
    f32 var_f7;
    f32 var_f7_2;
    f32 var_f8;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f1_8;
    f64 temp_f1_9;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    void *temp_r30;
    void *temp_r31;

    temp_f8 = *(f32*)((char*)(arg3)  + 0x4);
    temp_f10 = *(f32*)((char*)(arg3)  + 0x0);
    temp_r31 = (void *)((char *)(*(void **)((char *)(*(void **)((char *)arg1 + 0x30)) + 0x8)) + *(u32 *)((char *)arg2 + 0x70) * 0x90);
    temp_r30 = (void *)((char*)temp_r31 + 0x30);
    temp_f11 = *(f32*)((char*)(arg3)  + 0x8);
    var_f7 = *(f32*)((char*)(arg2)  + 0x58) * *(f32*)((char*)(arg2)  + 0x5c);
    *( f32 *)((char*)_spbuf32 + 44) = farg8;
    *( f32 *)((char*)_spbuf32 + 36) = (*(f32*)((char*)(temp_r31)  + 0x84) * temp_f11) + ((*(f32*)((char*)(temp_r31)  + 0x64) * temp_f10) + (*(f32*)((char*)(temp_r31)  + 0x74) * temp_f8));
    *( f32 *)((char*)_spbuf32 + 32) = (*(f32*)((char*)(temp_r31)  + 0x80) * temp_f11) + ((*(f32*)((char*)(temp_r31)  + 0x60) * temp_f10) + (*(f32*)((char*)(temp_r31)  + 0x70) * temp_f8));
    *( f32 *)((char*)_spbuf32 + 40) = (*(f32*)((char*)(temp_r31)  + 0x88) * temp_f11) + ((*(f32*)((char*)(temp_r31)  + 0x68) * temp_f10) + (*(f32*)((char*)(temp_r31)  + 0x78) * temp_f8));
    if (var_f7 > 0.0f) {
        temp_f1 = __frsqrte(var_f7);
        temp_f1_2 = 0.5 * temp_f1 * -(((f64) var_f7 * (temp_f1 * temp_f1)) - 3.0);
        temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f7 * (temp_f1_2 * temp_f1_2)) - 3.0);
        var_f7 = (f32) ((f64) var_f7 * (0.5 * temp_f1_3 * -(((f64) var_f7 * (temp_f1_3 * temp_f1_3)) - 3.0)));
    } else if (var_f7 < 0.0f) {
        var_f7 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 8) = var_f7;
        temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7F800000;
        switch (temp_r3) {                          /* switch 1; irregular */
        case 0x7F800000:                            /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:                                   /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:                                    /* switch 1 */
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f7 = __float_nan;
        }
    }
    var_f30 = var_f7;
    if (var_f7 > 0.9f) {
        var_f30 = 0.9f;
    }
    if ((u8) *(void**)((char*)(arg3)  + 0x14) != 0) {
        temp_f4 = -var_f30;
        temp_f7 = temp_f4 * *( f32 *)((char*)_spbuf32 + 36);
        temp_f8_2 = -*( f32 *)((char*)_spbuf32 + 40);
        temp_f6 = temp_f4 * *( f32 *)((char*)_spbuf32 + 32);
        var_f7_2 = (*(f32*)((char*)(temp_r30)  + 0x20) * temp_f8_2) + ((*(f32*)((char*)(temp_r31)  + 0x30) * temp_f6) + (*(f32*)((char*)(temp_r30)  + 0x10) * temp_f7));
        var_f6 = (*(f32*)((char*)(temp_r30)  + 0x24) * temp_f8_2) + ((*(f32*)((char*)(temp_r30)  + 0x4) * temp_f6) + (*(f32*)((char*)(temp_r30)  + 0x14) * temp_f7));
        var_f8 = (*(f32*)((char*)(temp_r30)  + 0x28) * temp_f8_2) + ((*(f32*)((char*)(temp_r30)  + 0x8) * temp_f6) + (*(f32*)((char*)(temp_r30)  + 0x18) * temp_f7));
    } else {
        temp_f29 = *(f32*)((char*)(arg2)  + 0x60) * *(f32*)((char*)(arg2)  + 0x64);
        fn_1_2A273C(temp_r31, temp_r30, &*( f32 *)((char*)_spbuf32 + 32), 0x14, &*( f32 *)((char*)_spbuf32 + 16), &*( f32 *)((char*)_spbuf32 + 12), var_f30, 0.0f, *(f32*)((char*)(arg1)  + 0x2c));
        temp_f0 = *(f32*)((char*)(temp_r31)  + 0x18);
        temp_f3 = *(f32*)((char*)(temp_r31)  + 0x8);
        var_f4 = (temp_f3 * temp_f3) + (temp_f0 * temp_f0);
        temp_f29_2 = *( f32 *)((char*)_spbuf32 + 12) * (-temp_f29 * temp_f29);
        if (var_f4 > 0.0f) {
            temp_f1_4 = __frsqrte(var_f4);
            temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0);
            temp_f1_6 = 0.5 * temp_f1_5 * -(((f64) var_f4 * (temp_f1_5 * temp_f1_5)) - 3.0);
            var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_6 * -(((f64) var_f4 * (temp_f1_6 * temp_f1_6)) - 3.0)));
        } else if (var_f4 < 0.0f) {
            var_f4 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 0) = var_f4;
            temp_r3_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
            switch (temp_r3_2) {                    /* switch 2; irregular */
            case 0x7F800000:                        /* switch 2 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 2;
                }
                break;
            case 0x0:                               /* switch 2 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                    var_r0_2 = 5;
                } else {
                    var_r0_2 = 3;
                }
                break;
            default:                                /* switch 2 */
                var_r0_2 = 4;
                break;
            }
            if (var_r0_2 == 1) {
                var_f4 = __float_nan;
            }
        }
        temp_f4_2 = 2.0f * temp_f29_2 * -((var_f30 * var_f4) - *(f32*)((char*)(temp_r31)  + 0x28));
        if (temp_f4_2 > 0.0f) {
            temp_f1_7 = __frsqrte(temp_f4_2);
            temp_f1_8 = 0.5 * temp_f1_7 * -(((f64) temp_f4_2 * (temp_f1_7 * temp_f1_7)) - 3.0);
            temp_f1_9 = 0.5 * temp_f1_8 * -(((f64) temp_f4_2 * (temp_f1_8 * temp_f1_8)) - 3.0);
            var_f2 = (f32) ((f64) temp_f4_2 * (0.5 * temp_f1_9 * -(((f64) temp_f4_2 * (temp_f1_9 * temp_f1_9)) - 3.0)));
        } else if (temp_f4_2 < 0.0f) {
            var_f2 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 4) = temp_f4_2;
            temp_r3_3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7F800000;
            switch (temp_r3_3) {                    /* switch 3; irregular */
            case 0x7F800000:                        /* switch 3 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = 2;
                }
                break;
            case 0x0:                               /* switch 3 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                    var_r0_3 = 5;
                } else {
                    var_r0_3 = 3;
                }
                break;
            default:                                /* switch 3 */
                var_r0_3 = 4;
                break;
            }
            if (var_r0_3 == 1) {
                var_f2 = __float_nan;
            } else {
                var_f2 = temp_f4_2;
            }
        }
        if (var_f2 > 0.00001f) {
            fn_1_2A273C(temp_r31, temp_r30, &*( f32 *)((char*)_spbuf32 + 16), 5, &*( f32 *)((char*)_spbuf32 + 16), &*( f32 *)((char*)_spbuf32 + 12), var_f30, var_f4, *(f32*)((char*)(arg1)  + 0x2c));
            fn_1_2A2BA4(temp_r31, temp_r30, &*( f32 *)((char*)_spbuf32 + 16), 0xA, &*( f32 *)((char*)_spbuf32 + 16), var_f30, *( f32 *)((char*)_spbuf32 + 12), temp_f29_2, *(f32*)((char*)(arg1)  + 0x2c));
        }
        temp_f6_2 = *(f32 *)((char *)_spbuf32 + 20) - *(f32 *)((char *)_spbuf32 + 36);
        temp_f7_2 = *( f32 *)((char*)_spbuf32 + 16) - *( f32 *)((char*)_spbuf32 + 32);
        temp_f8_3 = *(f32 *)((char *)_spbuf32 + 24) - *(f32 *)((char *)_spbuf32 + 40);
        var_f7_2 = (*(f32*)((char*)(temp_r30)  + 0x20) * temp_f8_3) + ((*(f32*)((char*)(temp_r31)  + 0x30) * temp_f7_2) + (*(f32*)((char*)(temp_r30)  + 0x10) * temp_f6_2));
        var_f6 = (*(f32*)((char*)(temp_r30)  + 0x24) * temp_f8_3) + ((*(f32*)((char*)(temp_r30)  + 0x4) * temp_f7_2) + (*(f32*)((char*)(temp_r30)  + 0x14) * temp_f6_2));
        var_f8 = (*(f32*)((char*)(temp_r30)  + 0x28) * temp_f8_3) + ((*(f32*)((char*)(temp_r30)  + 0x8) * temp_f7_2) + (*(f32*)((char*)(temp_r30)  + 0x18) * temp_f6_2));
    }
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((*(f32*)((char*)(temp_r31)  + 0x68) * var_f8) + ((*(f32*)((char*)(temp_r31)  + 0x60) * var_f7_2) + (*(f32*)((char*)(temp_r31)  + 0x64) * var_f6)));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((*(f32*)((char*)(temp_r31)  + 0x78) * var_f8) + ((*(u32*)((char*)(temp_r31)  + 0x70) * var_f7_2) + (*(f32*)((char*)(temp_r31)  + 0x74) * var_f6)));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((*(f32*)((char*)(temp_r31)  + 0x88) * var_f8) + ((*(f32*)((char*)(temp_r31)  + 0x80) * var_f7_2) + (*(f32*)((char*)(temp_r31)  + 0x84) * var_f6)));
    *(f32*)((char*)(arg0)  + 0xc) = 0.0f;
}
void fn_1_2A390C(void *arg0, u32 arg1) {
    f32 _spbuf32[41];
    s32 temp_r5_2;
    u32 temp_r0;
    u32 temp_r5;

    temp_r0 = *(u32*)((char*)(arg0)  + 0x4);
    if (arg1 > temp_r0) {
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 0), &lbl_1_bss_68B90, 0x30);
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 48), &lbl_1_bss_68B90, 0x30);
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 96), &lbl_1_bss_68B90, 0x30);
        temp_r5 = *(u32*)((char*)(arg0)  + 0x4);
        fn_1_2A3B90(arg0, (s32)(*(char**)((char*)(arg0)  + 0x8) + (temp_r5 * 0x90)), arg1 - temp_r5, &*( f32 *)((char*)_spbuf32 + 0));
        return;
    }
    if (arg1 < temp_r0) {
        temp_r5_2 = *(u32*)((char*)(arg0)  + 0x8);
        fn_1_2A3A38(arg0, (void *)((char *)(u32)temp_r5_2 + arg1 * 0x90), (void *)((char *)(u32)temp_r5_2 + temp_r0 * 0x90));
    }
}

}
