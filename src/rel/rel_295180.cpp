// REL unit .text 0x295180..0x29613C (carved from auto/tu_295180):
// fn_1_295180 factory alloc (fn_1_236D64 0x1F0, fn_1_294EB4 init,
// fn_1_28F3D0, field copies); fn_1_295214/fn_1_295428 pose/volume
// builders over the +0x34 array with slot-3 fills and fn_1_2F1DAC
// transforms; fn_1_295BA0 gate snapshot; fn_1_295C90/fn_1_295E04
// integrate items; fn_1_295FD8 deleting dtor stamp chain with two
// fn_1_2A6B1C(self,1) calls; fn_1_2960C8 transformed-point radius
// test.  EQUIVALENT, not matching (docs/EQUIVALENT.md).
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
extern f32 lbl_1_bss_66D5C;
extern f32 lbl_1_bss_68C50[];
extern char lbl_1_data_33E14[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_3663C;
extern char lbl_1_data_3683C;
extern char lbl_1_data_36BCC[];
extern char lbl_1_data_36C0C[];
extern char lbl_1_data_3CF0;
extern float lbl_1_rodata_1B248;
extern f32 lbl_1_rodata_1B270;
extern f32 lbl_1_rodata_1B278;
extern f32 lbl_1_rodata_1B27C;

typedef void (*SlotFn_fn_1_295428_1)(void*, void*, void*, f32);
typedef void (*SlotFn_fn_1_295428_2)(void*, void*, void*, f32);

extern "C" {
void * fn_1_295180(void *arg0, s32 arg1);
void fn_1_295214(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 arg_sp2C);
s32 fn_1_295428(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp5C, f32 arg_sp7C);
s32 fn_1_295BA0(void *arg0);
void fn_1_295C90(void *arg0, void *arg1);
void fn_1_295E04(void *arg0, f32 farg0, f32 arg_sp4C, f32 arg_sp5C, f32 arg_sp6C);
void * fn_1_295FD8(void *arg0, s16 arg1);
u32 fn_1_2960C8(void *arg0, void *arg1);
void fn_1_2321F8(void* self, int zero);
void* fn_1_236D64(u32 arg0, int align);
void fn_1_236F64(void *ptr, s32 size, s32 align);
void fn_1_28EE64(void* self);
s32 fn_1_28F3D0(void *, void *);
void *fn_1_294EB4(void *arg0, s32 arg1, void *arg2, f32 farg0, f32 farg1);
void fn_1_294FF4(f32 *arg0, f32 *arg1);
void fn_1_2A6B1C(void* self, int one);
s32 fn_1_2F10CC(f32 *);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1E2C(void* a, void* b);
void fn_1_2F1E90(void* a, f32* b);

void * fn_1_295180(void *arg0, s32 arg1) {
    void *temp_r3;

    temp_r3 = fn_1_236D64(0x1F0, 8);
    *(u32*)((char*)(temp_r3)  + 0x4) = 0x1F0;
    if (temp_r3 != NULL) {
        fn_1_294EB4(temp_r3, arg1, (void *)((char*)arg0 + 0x60), *(f32*)((char*)(arg0)  + 0x1e0), *(f32*)((char*)(arg0)  + 0x134));
    }
    fn_1_28F3D0(temp_r3, arg0);
    *(u32*)((char*)(temp_r3)  + 0x1d0) = (s32) *(u32*)((char*)(arg0)  + 0x1d0);
    *(u8*)((char*)(temp_r3)  + 0x58) = (u8) *(u8*)((char*)(arg0)  + 0x58);
    *(u32*)((char*)(temp_r3)  + 0x54) = (s32) *(u32*)((char*)(arg0)  + 0x54);
    return temp_r3;
}
void fn_1_295214(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 arg_sp2C) {
    f32 _spbuf32[28];
    f32 temp_f0;
    f32 temp_f28;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r3;
    s32 var_r0;

    var_f30 = *(f32*)((char*)(arg2)  + 0x4);
    var_f31 = *(f32*)((char*)(arg2)  + 0x0);
    var_f29 = *(f32*)((char*)(arg2)  + 0x8);
    var_f4 = (var_f29 * var_f29) + ((var_f31 * var_f31) + (var_f30 * var_f30));
    if (var_f4 > 0.0f) {
        temp_f1 = __frsqrte(var_f4);
        temp_f1_2 = 0.5 * temp_f1 * -(((f64) var_f4 * (temp_f1 * temp_f1)) - 3.0);
        temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
        var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0)));
    } else if (var_f4 < 0.0f) {
        var_f4 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 0) = var_f4;
        temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
        switch (temp_r3) {                          /* irregular */
        case 0x7F800000:
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f4 = __float_nan;
        }
    }
    if (var_f4 != 0.0f) {
        temp_f0 = 1.0f / var_f4;
        var_f31 *= temp_f0;
        var_f30 *= temp_f0;
        var_f29 *= temp_f0;
    }
    temp_f28 = *(f32*)((char*)(arg1)  + 0x1e0);
    fn_1_28EE64(arg1);
    temp_f6 = *(f32*)((char*)(arg1)  + 0x174);
    temp_f7 = *(f32*)((char*)(arg1)  + 0x178);
    temp_f8 = *(f32*)((char*)(arg1)  + 0x17c);
    *( f32 *)((char*)_spbuf32 + 16) = temp_f6;
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((f32) temp_f6 + (temp_f28 * var_f31));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((f32) temp_f7 + (temp_f28 * var_f30));
    *( f32 *)((char*)_spbuf32 + 20) = temp_f7;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f8;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f6;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f7;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f8;
    *( f32 *)((char*)_spbuf32 + 44) = arg_sp2C;
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((f32) temp_f8 + (temp_f28 * var_f29));
}
s32 fn_1_295428(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp5C, f32 arg_sp7C) {
    f32 _spbuf32[75];
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_6;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f31;
    f32 var_f8;
    f32 var_f8_2;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f5_3;
    f64 temp_f5_4;
    f64 temp_f5_5;
    f64 temp_f5_7;
    f64 temp_f5_8;
    f64 temp_f5_9;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r3;
    u8 var_r0;

    var_r0 = 0;
    if (!(*(f32*)((char*)(arg0)  + 0x20) > *(f32*)((char*)(arg1)  + 0xf0)) && !(*(f32*)((char*)(arg0)  + 0x30) < *(f32*)((char*)(arg1)  + 0xe0)) && !(*(f32*)((char*)(arg0)  + 0x24) > *(f32*)((char*)(arg1)  + 0xf4)) && !(*(f32*)((char*)(arg0)  + 0x34) < *(f32*)((char*)(arg1)  + 0xe4)) && !(*(f32*)((char*)(arg0)  + 0x28) > *(f32*)((char*)(arg1)  + 0xf8)) && !(*(f32*)((char*)(arg0)  + 0x38) < *(f32*)((char*)(arg1)  + 0xe8))) {
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        return 0;
    }
    *( f32 *)((char*)_spbuf32 + 128) = *(f32*)((char*)(arg1)  + 0xa0);
    *( f32 *)((char*)_spbuf32 + 132) = *(f32*)((char*)(arg1)  + 0xa4);
    *( f32 *)((char*)_spbuf32 + 136) = *(f32*)((char*)(arg1)  + 0xa8);
    *( f32 *)((char*)_spbuf32 + 140) = *(f32*)((char*)(arg1)  + 0xac);
    *( f32 *)((char*)_spbuf32 + 112) = *(f32*)((char*)(arg1)  + 0xd0);
    *( f32 *)((char*)_spbuf32 + 116) = *(f32*)((char*)(arg1)  + 0xd4);
    *( f32 *)((char*)_spbuf32 + 120) = *(f32*)((char*)(arg1)  + 0xd8);
    *( f32 *)((char*)_spbuf32 + 124) = *(f32*)((char*)(arg1)  + 0xdc);
    fn_1_28EE64(arg0);
    fn_1_2F1E90((void *)((char*)arg0 + 0x190), &*( f32 *)((char*)_spbuf32 + 128));
    fn_1_28EE64(arg0);
    fn_1_2F1E2C((void *)((char*)arg0 + 0x190), &*( f32 *)((char*)_spbuf32 + 112));
    temp_f2 = *(f32*)((char*)(arg0)  + 0x1e0);
    temp_f7 = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4) - *( f32 *)((char*)_spbuf32 + 132);
    temp_f6 = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0) - *( f32 *)((char*)_spbuf32 + 128);
    temp_f5 = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8) - *( f32 *)((char*)_spbuf32 + 136);
    temp_f30 = (temp_f5 * *( f32 *)((char*)_spbuf32 + 120)) + ((temp_f6 * *( f32 *)((char*)_spbuf32 + 112)) + (temp_f7 * *( f32 *)((char*)_spbuf32 + 116)));
    temp_f4 = (temp_f2 * temp_f2) - -((temp_f30 * temp_f30) - ((temp_f5 * temp_f5) + ((temp_f6 * temp_f6) + (temp_f7 * temp_f7))));
    if (temp_f4 < 0.0f) {
        return 0;
    }
    if (temp_f4 > 0.0f) {
        temp_f1 = __frsqrte(temp_f4);
        temp_f1_2 = 0.5 * temp_f1 * -(((f64) temp_f4 * (temp_f1 * temp_f1)) - 3.0);
        temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) temp_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
        var_f31 = (f32) ((f64) temp_f4 * (0.5 * temp_f1_3 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - 3.0)));
    } else if (temp_f4 < 0.0f) {
        var_f31 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 8) = temp_f4;
        temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7F800000;
        switch (temp_r3) {                          /* switch 1; irregular */
        case 0x7F800000:                            /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 2;
            }
            break;
        case 0x0:                                   /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                var_r0_2 = 5;
            } else {
                var_r0_2 = 3;
            }
            break;
        default:                                    /* switch 1 */
            var_r0_2 = 4;
            break;
        }
        if (var_r0_2 == 1) {
            var_f31 = __float_nan;
        } else {
            var_f31 = temp_f4;
        }
    }
    temp_f27 = temp_f30 - var_f31;
    var_r3 = 0;
    0.0f;
    if (temp_f27 == 0.0f) {
        0.0f;
        if (temp_f27 == *(f32*)((char*)(arg1)  + 0xc0)) {
            temp_f4_2 = temp_f27 * *(f32*)((char*)(arg1)  + 0xd0);
            temp_f5_2 = *(f32*)((char*)(arg1)  + 0xa0);
            temp_f2_2 = temp_f27 * *(f32*)((char*)(arg1)  + 0xd4);
            temp_f3 = *(f32*)((char*)(arg1)  + 0xa4);
            temp_f1_4 = *(f32*)((char*)(arg1)  + 0xa8);
            temp_f28 = temp_f1_4 + (temp_f27 * *(f32*)((char*)(arg1)  + 0xd8));
            fn_1_28EE64(arg0);
            temp_f8 = *(f32*)((char*)(arg0)  + 0x178);
            temp_f7_2 = *(f32*)((char*)(arg0)  + 0x174);
            temp_f9 = *(f32*)((char*)(arg0)  + 0x17c);
            *( f32 *)((char*)_spbuf32 + 36) = temp_f8;
            var_f1 = (temp_f3 + temp_f2_2) - (f32) temp_f8;
            *( f32 *)((char*)_spbuf32 + 84) = temp_f8;
            var_f0 = (temp_f5_2 + temp_f4_2) - (f32) temp_f7_2;
            var_f2 = temp_f28 - (f32) temp_f9;
            *( f32 *)((char*)_spbuf32 + 32) = temp_f7_2;
            *( f32 *)((char*)_spbuf32 + 40) = temp_f9;
            *( f32 *)((char*)_spbuf32 + 80) = temp_f7_2;
            *( f32 *)((char*)_spbuf32 + 88) = temp_f9;
            var_f8 = (var_f2 * var_f2) + ((var_f0 * var_f0) + (var_f1 * var_f1));
            *( f32 *)((char*)_spbuf32 + 92) = arg_sp3C;
            *( f32 *)((char*)_spbuf32 + 96) = var_f0;
            *( f32 *)((char*)_spbuf32 + 100) = var_f1;
            *( f32 *)((char*)_spbuf32 + 104) = var_f2;
            if (var_f8 > 0.0f) {
                temp_f5_3 = __frsqrte(var_f8);
                temp_f5_4 = 0.5 * temp_f5_3 * -(((f64) var_f8 * (temp_f5_3 * temp_f5_3)) - 3.0);
                temp_f5_5 = 0.5 * temp_f5_4 * -(((f64) var_f8 * (temp_f5_4 * temp_f5_4)) - 3.0);
                var_f8 = (f32) ((f64) var_f8 * (0.5 * temp_f5_5 * -(((f64) var_f8 * (temp_f5_5 * temp_f5_5)) - 3.0)));
            } else if (var_f8 < 0.0f) {
                var_f8 = __float_nan;
            } else {
                *( f32 *)((char*)_spbuf32 + 4) = var_f8;
                temp_r3_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7F800000;
                switch (temp_r3_2) {                /* switch 2; irregular */
                case 0x7F800000:                    /* switch 2 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                        var_r0_3 = 1;
                    } else {
                        var_r0_3 = 2;
                    }
                    break;
                case 0x0:                           /* switch 2 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                        var_r0_3 = 5;
                    } else {
                        var_r0_3 = 3;
                    }
                    break;
                default:                            /* switch 2 */
                    var_r0_3 = 4;
                    break;
                }
                if (var_r0_3 == 1) {
                    var_f8 = __float_nan;
                }
            }
            if (var_f8 != 0.0f) {
                temp_f4_3 = 1.0f / var_f8;
                var_f0 *= temp_f4_3;
                var_f1 *= temp_f4_3;
                var_f2 *= temp_f4_3;
            }
            temp_f4_4 = *(f32*)((char*)(*(void**)((char*)(arg0) + 0x18)) + 0x1b8);
            *( void* *)((char*)_spbuf32 + 192) = &lbl_1_data_3CF0;
            *( void* *)((char*)_spbuf32 + 192) = &lbl_1_data_33E14;
            *( f32 *)((char*)_spbuf32 + 200) = temp_f27;
            *( f32 *)((char*)_spbuf32 + 208) = var_f0;
            *( f32 *)((char*)_spbuf32 + 212) = var_f1;
            *( f32 *)((char*)_spbuf32 + 216) = var_f2;
            *( f32 *)((char*)_spbuf32 + 220) = arg_sp7C;
            *(void **)((char *)_spbuf32 + 224) = arg0;
            *( f32 *)((char*)_spbuf32 + 228) = temp_f4_4;
            *( f32 *)((char*)_spbuf32 + 232) = -1;(((SlotFn_fn_1_295428_1*)(*(void**)((char*)(arg1) + 0)))[3])(arg1, &*( void* *)((char*)_spbuf32 + 192), &lbl_1_data_33E14, temp_f4_4);
            var_r3 = 1;
            *( void* *)((char*)_spbuf32 + 192) = &lbl_1_data_33E14;
            *( void* *)((char*)_spbuf32 + 192) = &lbl_1_data_3CF0;
        }
    }
    temp_f28_2 = temp_f30 + var_f31;
    0.0f;
    if (temp_f28_2 == 0.0f) {
        0.0f;
        if (temp_f28_2 == *(f32*)((char*)(arg1)  + 0xc0)) {
            temp_f4_5 = temp_f28_2 * *(f32*)((char*)(arg1)  + 0xd0);
            temp_f5_6 = *(f32*)((char*)(arg1)  + 0xa0);
            temp_f2_3 = temp_f28_2 * *(f32*)((char*)(arg1)  + 0xd4);
            temp_f3_2 = *(f32*)((char*)(arg1)  + 0xa4);
            temp_f1_5 = *(f32*)((char*)(arg1)  + 0xa8);
            temp_f29 = temp_f1_5 + (temp_f28_2 * *(f32*)((char*)(arg1)  + 0xd8));
            fn_1_28EE64(arg0);
            temp_f8_2 = *(f32*)((char*)(arg0)  + 0x178);
            temp_f7_3 = *(f32*)((char*)(arg0)  + 0x174);
            temp_f9_2 = *(f32*)((char*)(arg0)  + 0x17c);
            *( f32 *)((char*)_spbuf32 + 20) = temp_f8_2;
            var_f1_2 = (temp_f3_2 + temp_f2_3) - (f32) temp_f8_2;
            *( f32 *)((char*)_spbuf32 + 52) = temp_f8_2;
            var_f0_2 = (temp_f5_6 + temp_f4_5) - (f32) temp_f7_3;
            var_f2_2 = temp_f29 - (f32) temp_f9_2;
            *( f32 *)((char*)_spbuf32 + 16) = temp_f7_3;
            *( f32 *)((char*)_spbuf32 + 24) = temp_f9_2;
            *( f32 *)((char*)_spbuf32 + 48) = temp_f7_3;
            *( f32 *)((char*)_spbuf32 + 56) = temp_f9_2;
            var_f8_2 = (var_f2_2 * var_f2_2) + ((var_f0_2 * var_f0_2) + (var_f1_2 * var_f1_2));
            *( f32 *)((char*)_spbuf32 + 60) = arg_sp2C;
            *( f32 *)((char*)_spbuf32 + 64) = var_f0_2;
            *( f32 *)((char*)_spbuf32 + 68) = var_f1_2;
            *( f32 *)((char*)_spbuf32 + 72) = var_f2_2;
            if (var_f8_2 > 0.0f) {
                temp_f5_7 = __frsqrte(var_f8_2);
                temp_f5_8 = 0.5 * temp_f5_7 * -(((f64) var_f8_2 * (temp_f5_7 * temp_f5_7)) - 3.0);
                temp_f5_9 = 0.5 * temp_f5_8 * -(((f64) var_f8_2 * (temp_f5_8 * temp_f5_8)) - 3.0);
                var_f8_2 = (f32) ((f64) var_f8_2 * (0.5 * temp_f5_9 * -(((f64) var_f8_2 * (temp_f5_9 * temp_f5_9)) - 3.0)));
            } else if (var_f8_2 < 0.0f) {
                var_f8_2 = __float_nan;
            } else {
                *( f32 *)((char*)_spbuf32 + 0) = var_f8_2;
                temp_r3_3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
                switch (temp_r3_3) {                /* switch 3; irregular */
                case 0x7F800000:                    /* switch 3 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 2;
                    }
                    break;
                case 0x0:                           /* switch 3 */
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                        var_r0_4 = 5;
                    } else {
                        var_r0_4 = 3;
                    }
                    break;
                default:                            /* switch 3 */
                    var_r0_4 = 4;
                    break;
                }
                if (var_r0_4 == 1) {
                    var_f8_2 = __float_nan;
                }
            }
            if (var_f8_2 != 0.0f) {
                temp_f4_6 = 1.0f / var_f8_2;
                var_f0_2 *= temp_f4_6;
                var_f1_2 *= temp_f4_6;
                var_f2_2 *= temp_f4_6;
            }
            temp_f4_7 = *(f32*)((char*)(*(void**)((char*)(arg0) + 0x18)) + 0x1b8);
            *( void* *)((char*)_spbuf32 + 144) = &lbl_1_data_3CF0;
            *( void* *)((char*)_spbuf32 + 144) = &lbl_1_data_33E14;
            *( f32 *)((char*)_spbuf32 + 152) = temp_f28_2;
            *( f32 *)((char*)_spbuf32 + 160) = var_f0_2;
            *( f32 *)((char*)_spbuf32 + 164) = var_f1_2;
            *( f32 *)((char*)_spbuf32 + 168) = var_f2_2;
            *( f32 *)((char*)_spbuf32 + 172) = arg_sp5C;
            *(void **)((char *)_spbuf32 + 176) = arg0;
            *( f32 *)((char*)_spbuf32 + 180) = temp_f4_7;
            *( f32 *)((char*)_spbuf32 + 184) = -1;(((SlotFn_fn_1_295428_2*)(*(void**)((char*)(arg1) + 0)))[3])(arg1, &*( void* *)((char*)_spbuf32 + 144), &lbl_1_data_33E14, temp_f4_7);
            var_r3 = 1;
            *( void* *)((char*)_spbuf32 + 144) = &lbl_1_data_33E14;
            *( void* *)((char*)_spbuf32 + 144) = &lbl_1_data_3CF0;
        }
    }
    return var_r3;
}
s32 fn_1_295BA0(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;

    temp_f5 = *(f32*)((char*)(arg0)  + 0x1e0);
    *(f32*)((char*)(arg0)  + 0x130) = (f32) (temp_f5 * (temp_f5 * (4.1887903f * temp_f5)));
    temp_f6 = *(f32*)((char*)(arg0)  + 0x1e0);
    temp_f5_2 = 12.566371f * temp_f6;
    temp_f1 = 1.0f / *(f32*)((char*)(arg0)  + 0x130);
    *(f32*)((char*)(arg0)  + 0x120) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x124) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x128) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8);
    temp_f4 = 2.0f * temp_f6;
    *(f32*)((char*)(arg0)  + 0x12c) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc);
    temp_f2 = temp_f6 * (temp_f5_2 * temp_f6);
    temp_f31 = ((temp_f2 * (temp_f4 * temp_f6)) / 15.0f) * temp_f1;
    fn_1_2F10CC((f32 *)((char *)arg0 + 0xF0));
    *(f32*)((char*)(arg0)  + 0xf0) = temp_f31;
    *(f32*)((char*)(arg0)  + 0x104) = temp_f31;
    *(f32*)((char*)(arg0)  + 0x118) = temp_f31;
    return 1;
}
void fn_1_295C90(void *arg0, void *arg1) {
    f32 _spbuf32[32];
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    *( f32 *)((char*)_spbuf32 + 32) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 36) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4);
    *( f32 *)((char*)_spbuf32 + 40) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 44) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc);
    *( f32 *)((char*)_spbuf32 + 48) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 52) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4);
    *( f32 *)((char*)_spbuf32 + 56) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 60) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc);
    temp_f0 = 2.0f * *(f32*)((char*)(arg1)  + 0x1e0);
    *( f32 *)((char*)_spbuf32 + 16) = temp_f0;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f0;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f0;
    fn_1_294FF4(&*( f32 *)((char*)_spbuf32 + 32), &*( f32 *)((char*)_spbuf32 + 16));
    temp_f6 = *( f32 *)((char*)_spbuf32 + 52) - *( f32 *)((char*)_spbuf32 + 36);
    temp_f7 = *( f32 *)((char*)_spbuf32 + 48) - *( f32 *)((char*)_spbuf32 + 32);
    temp_f10 = 0.5f * temp_f6;
    temp_f3 = *(f32*)((char*)(arg1)  + 0x84);
    temp_f5 = *( f32 *)((char*)_spbuf32 + 56) - *( f32 *)((char*)_spbuf32 + 40);
    temp_f9 = 0.5f * temp_f7;
    temp_f1 = *(f32*)((char*)(arg1)  + 0x88);
    temp_f8 = *(f32*)((char*)(arg1)  + 0x8c);
    temp_f11 = 0.5f * temp_f5;
    *( f32 *)((char*)_spbuf32 + 0) = temp_f7;
    temp_f4 = temp_f3 - temp_f9;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f1 - temp_f10;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f4;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f8 - temp_f11;
    *( f32 *)((char*)_spbuf32 + 48) = temp_f3 + temp_f9;
    *( f32 *)((char*)_spbuf32 + 52) = temp_f1 + temp_f10;
    *( f32 *)((char*)_spbuf32 + 56) = temp_f8 + temp_f11;
    *(f32*)((char*)(arg0)  + 0x0) = temp_f4;
    *( f32 *)((char*)_spbuf32 + 4) = temp_f6;
    *(f32*)((char*)(arg0)  + 0x4) = *( f32 *)((char*)_spbuf32 + 36);
    *( f32 *)((char*)_spbuf32 + 8) = temp_f5;
    *(f32*)((char*)(arg0)  + 0x8) = *( f32 *)((char*)_spbuf32 + 40);
    *(f32*)((char*)(arg0)  + 0xc) = *( f32 *)((char*)_spbuf32 + 44);
    *(f32*)((char*)(arg0)  + 0x10) = *( f32 *)((char*)_spbuf32 + 48);
    *(f32*)((char*)(arg0)  + 0x14) = *( f32 *)((char*)_spbuf32 + 52);
    *(f32*)((char*)(arg0)  + 0x18) = *( f32 *)((char*)_spbuf32 + 56);
    *(f32*)((char*)(arg0)  + 0x1c) = *( f32 *)((char*)_spbuf32 + 60);
}
void fn_1_295E04(void *arg0, f32 farg0, f32 arg_sp4C, f32 arg_sp5C, f32 arg_sp6C) {
    f32 _spbuf32[41];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f9;

    temp_f3 = -lbl_1_bss_66D5C;
    *( f32 *)((char*)_spbuf32 + 64) = lbl_1_bss_66D5C;
    *( f32 *)((char*)_spbuf32 + 68) = lbl_1_bss_66D5C;
    *( f32 *)((char*)_spbuf32 + 72) = lbl_1_bss_66D5C;
    *( f32 *)((char*)_spbuf32 + 80) = temp_f3;
    *( f32 *)((char*)_spbuf32 + 84) = temp_f3;
    *( f32 *)((char*)_spbuf32 + 88) = temp_f3;
    temp_f0 = (2.0f * *(f32*)((char*)(arg0)  + 0x1e0)) + farg0;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f0;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f0;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f0;
    fn_1_294FF4(&*( f32 *)((char*)_spbuf32 + 64), &*( f32 *)((char*)_spbuf32 + 32));
    fn_1_28EE64(arg0);
    temp_f11 = *( f32 *)((char*)_spbuf32 + 80) - *( f32 *)((char*)_spbuf32 + 64);
    temp_f10 = *( f32 *)((char*)_spbuf32 + 84) - *( f32 *)((char*)_spbuf32 + 68);
    temp_f5 = 0.5f * temp_f11;
    temp_f2 = *(f32*)((char*)(arg0)  + 0x174);
    temp_f9 = *( f32 *)((char*)_spbuf32 + 88) - *( f32 *)((char*)_spbuf32 + 72);
    temp_f6 = 0.5f * temp_f10;
    temp_f3_2 = *(f32*)((char*)(arg0)  + 0x178);
    temp_f4 = *(f32*)((char*)(arg0)  + 0x17c);
    temp_f1 = temp_f2 - temp_f5;
    temp_f12 = 0.5f * temp_f9;
    temp_f0_2 = temp_f2 + temp_f5;
    temp_f2_2 = temp_f3_2 - temp_f6;
    *( f32 *)((char*)_spbuf32 + 64) = temp_f1;
    temp_f7 = temp_f3_2 + temp_f6;
    temp_f5_2 = temp_f0_2 + temp_f1;
    temp_f1_2 = temp_f4 - temp_f12;
    temp_f6_2 = temp_f4 + temp_f12;
    *( f32 *)((char*)_spbuf32 + 68) = temp_f2_2;
    temp_f4_2 = temp_f7 + temp_f2_2;
    temp_f2_3 = 0.5f * temp_f5_2;
    *( f32 *)((char*)_spbuf32 + 72) = temp_f1_2;
    temp_f3_3 = temp_f6_2 + temp_f1_2;
    temp_f1_3 = 0.5f * temp_f4_2;
    *( f32 *)((char*)_spbuf32 + 80) = temp_f0_2;
    *( f32 *)((char*)_spbuf32 + 84) = temp_f7;
    *( f32 *)((char*)_spbuf32 + 88) = temp_f6_2;
    *( f32 *)((char*)_spbuf32 + 48) = temp_f2_3;
    *( f32 *)((char*)_spbuf32 + 52) = temp_f1_3;
    *( f32 *)((char*)_spbuf32 + 56) = 0.5f * temp_f3_3;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f11;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f10;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f9;
    *( f32 *)((char*)_spbuf32 + 0) = temp_f5_2;
    *( f32 *)((char*)_spbuf32 + 4) = temp_f4_2;
    *( f32 *)((char*)_spbuf32 + 8) = temp_f3_3;
    fn_1_2F1884(&*( f32 *)((char*)_spbuf32 + 96), (void *)(*(u32 *)((char *)(arg0) + 0xe0)));
    fn_1_2F1E90(&*( f32 *)((char*)_spbuf32 + 96), &*( f32 *)((char*)_spbuf32 + 48));
    *(f32*)((char*)(arg0)  + 0x20) = *( f32 *)((char*)_spbuf32 + 64);
    *(f32*)((char*)(arg0)  + 0x24) = *( f32 *)((char*)_spbuf32 + 68);
    *(f32*)((char*)(arg0)  + 0x28) = *( f32 *)((char*)_spbuf32 + 72);
    *(f32*)((char*)(arg0)  + 0x2c) = arg_sp5C;
    *(f32*)((char*)(arg0)  + 0x30) = *( f32 *)((char*)_spbuf32 + 80);
    *(f32*)((char*)(arg0)  + 0x34) = *( f32 *)((char*)_spbuf32 + 84);
    *(f32*)((char*)(arg0)  + 0x38) = *( f32 *)((char*)_spbuf32 + 88);
    *(f32*)((char*)(arg0)  + 0x3c) = arg_sp6C;
    *(f32*)((char*)(arg0)  + 0x40) = *( f32 *)((char*)_spbuf32 + 48);
    *(f32*)((char*)(arg0)  + 0x44) = *( f32 *)((char*)_spbuf32 + 52);
    *(f32*)((char*)(arg0)  + 0x48) = *( f32 *)((char*)_spbuf32 + 56);
    *(f32*)((char*)(arg0)  + 0x4c) = arg_sp4C;
}
void * fn_1_295FD8(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36BCC;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36C0C;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3683C;
                if (temp_cr0_eq == 0) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3663C;
                    fn_1_2A6B1C(arg0, 1);
                    if (arg0 != NULL) {
                        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33E84;
                        fn_1_2A6B1C(arg0, 1);
                        if ((((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL)) {
                            fn_1_2321F8((void *)((char*)arg0 + 8), 0);
                        }
                        if (arg0 != NULL) {
                            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32 *)((char *)arg0 + 0x4), 8);
        }
    }
    return arg0;
}
u32 fn_1_2960C8(void *arg0, void *arg1) {
    f32 buf[4];
    fn_1_2F1DAC(buf, (void *)((char *)arg0 + 0xA0), arg1);
    f32 sum = buf[1] * buf[1] + buf[0] * buf[0] + buf[2] * buf[2];
    f32 bound = *(f32 *)((char *)arg0 + 0x1E0);
    return sum > bound * bound ? 1 : 0;
}

}
