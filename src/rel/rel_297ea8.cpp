// REL unit .text 0x297EA8..0x2987B4 (carved from auto/tu_297ea8):
// fn_1_297EA8 copies arg1 fields into arg0, normalises the
// +0x80 vec3 (frsqrte, unset stack lanes as zero), then blends
// through fn_1_297B50/fn_1_2A0364/fn_1_2A0400 into +0x38/+0x54;
// fn_1_2986CC is the matching ctor (fn_1_29A8AC forward, stamp,
// zero/one field inits, two fn_80007024 arrays, fn_1_297EA8 call).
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
extern f32 lbl_1_data_3706C;


extern "C" {
void fn_1_297EA8(void *arg0, void *arg1);
void * fn_1_2986CC(void *arg0, void*arg1, void *arg2, s32 arg3, s32 arg4);
void fn_1_25BF20(void* p);
void fn_1_297B50(void *arg0, void *arg1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
void fn_1_29A8AC(void *arg0, void *arg1, s32 arg3, s32 arg4, s32 size1, s32 size2);
s32 fn_1_2A0364(f32 *, void*, void *);
s32 fn_1_2A0400(f32 *, void*, void *, f32, f32, f32, f32, f32);
s32 fn_1_2A04F8(f32 *, void *, f32, f32);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
f64 fn_800821C8(f32 y, f32 x);

void fn_1_297EA8(void *arg0, void *arg1) {
    f32 arg_sp24 = 0.0f;
    f32 arg_sp28 = 0.0f;
    f32 arg_sp34 = 0.0f;
    f32 arg_sp38 = 0.0f;
    f32 arg_sp44 = 0.0f;
    f32 arg_sp48 = 0.0f;
    f32 arg_sp54 = 0.0f;
    f32 arg_sp58 = 0.0f;
    f32 arg_sp64 = 0.0f;
    f32 arg_sp68 = 0.0f;
    f32 arg_sp74 = 0.0f;
    f32 arg_sp78 = 0.0f;
    f32 arg_sp84 = 0.0f;
    f32 arg_sp88 = 0.0f;
    f32 _spbuf32[65];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_13;
    f32 temp_f1_17;
    f32 temp_f1_18;
    f32 temp_f1_19;
    f32 temp_f1_5;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f3;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f4_3;
    f32 var_f4_4;
    f32 var_f5;
    f32 var_f5_2;
    f32 var_f5_3;
    f64 temp_f1_10;
    f64 temp_f1_11;
    f64 temp_f1_12;
    f64 temp_f1_14;
    f64 temp_f1_15;
    f64 temp_f1_16;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f1_8;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    u8 temp_r5;

    *(f32*)((char*)(arg0)  + 0x18) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x1c) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x60) = (f32) *(f32*)((char*)(arg1)  + 0x40);
    *(f32*)((char*)(arg0)  + 0x64) = (f32) *(f32*)((char*)(arg1)  + 0x44);
    *(f32*)((char*)(arg0)  + 0x68) = (f32) *(f32*)((char*)(arg1)  + 0x48);
    *(f32*)((char*)(arg0)  + 0x70) = (f32) *(f32*)((char*)(arg1)  + 0x50);
    *(f32*)((char*)(arg0)  + 0x74) = (f32) *(f32*)((char*)(arg1)  + 0x54);
    *(f32*)((char*)(arg0)  + 0x78) = (f32) *(f32*)((char*)(arg1)  + 0x58);
    *(f32*)((char*)(arg0)  + 0x80) = (f32) *(f32*)((char*)(arg1)  + 0x60);
    *(f32*)((char*)(arg0)  + 0x84) = (f32) *(f32*)((char*)(arg1)  + 0x64);
    *(f32*)((char*)(arg0)  + 0x88) = (f32) *(f32*)((char*)(arg1)  + 0x68);
    *(f32*)((char*)(arg0)  + 0x90) = (f32) *(f32*)((char*)(arg1)  + 0x70);
    *(f32*)((char*)(arg0)  + 0x94) = (f32) *(f32*)((char*)(arg1)  + 0x74);
    var_f3 = 0.0f;
    *(f32*)((char*)(arg0)  + 0x98) = (f32) *(f32*)((char*)(arg1)  + 0x78);
    temp_f1 = *(f32*)((char*)(arg0)  + 0x80);
    temp_f0 = *(f32*)((char*)(arg0)  + 0x84);
    temp_f2 = *(f32*)((char*)(arg0)  + 0x88);
    var_f4 = (temp_f2 * temp_f2) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0));
    if (var_f4 != 0.0f) {
        if (var_f4 > 0.0f) {
            temp_f1_2 = __frsqrte(var_f4);
            temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
            temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0);
            var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0)));
        } else if (var_f4 < 0.0f) {
            var_f4 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 12) = var_f4;
            temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 12) & 0x7F800000;
            switch (temp_r3) {                      /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 12) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 12) & 0x7FFFFF) {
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
                var_f4 = __float_nan;
            }
        }
        var_f3 = 1.0f / var_f4;
    }
    var_f5 = 0.0f;
    *(f32*)((char*)(arg0)  + 0x80) = (f32) (*(f32*)((char*)(arg0)  + 0x80) * var_f3);
    *(f32*)((char*)(arg0)  + 0x84) = (f32) (*(f32*)((char*)(arg0)  + 0x84) * var_f3);
    *(f32*)((char*)(arg0)  + 0x88) = (f32) (*(f32*)((char*)(arg0)  + 0x88) * var_f3);
    temp_f1_5 = *(f32*)((char*)(arg0)  + 0x90);
    temp_f0_2 = *(f32*)((char*)(arg0)  + 0x94);
    temp_f2_2 = *(f32*)((char*)(arg0)  + 0x98);
    var_f4_2 = (temp_f2_2 * temp_f2_2) + ((temp_f1_5 * temp_f1_5) + (temp_f0_2 * temp_f0_2));
    if (var_f4_2 != 0.0f) {
        if (var_f4_2 > 0.0f) {
            temp_f1_6 = __frsqrte(var_f4_2);
            temp_f1_7 = 0.5 * temp_f1_6 * -(((f64) var_f4_2 * (temp_f1_6 * temp_f1_6)) - 3.0);
            temp_f1_8 = 0.5 * temp_f1_7 * -(((f64) var_f4_2 * (temp_f1_7 * temp_f1_7)) - 3.0);
            var_f4_2 = (f32) ((f64) var_f4_2 * (0.5 * temp_f1_8 * -(((f64) var_f4_2 * (temp_f1_8 * temp_f1_8)) - 3.0)));
        } else if (var_f4_2 < 0.0f) {
            var_f4_2 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 8) = var_f4_2;
            temp_r3_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7F800000;
            switch (temp_r3_2) {                    /* switch 2; irregular */
            case 0x7F800000:                        /* switch 2 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 2;
                }
                break;
            case 0x0:                               /* switch 2 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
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
                var_f4_2 = __float_nan;
            }
        }
        var_f5 = 1.0f / var_f4_2;
    }
    *(f32*)((char*)(arg0)  + 0x90) = (f32) (*(f32*)((char*)(arg0)  + 0x90) * var_f5);
    *(f32*)((char*)(arg0)  + 0x94) = (f32) (*(f32*)((char*)(arg0)  + 0x94) * var_f5);
    var_f5_2 = 0.0f;
    *(f32*)((char*)(arg0)  + 0x98) = (f32) (*(f32*)((char*)(arg0)  + 0x98) * var_f5);
    *(f32*)((char*)(arg0)  + 0xc0) = (f32) *(f32*)((char*)(arg0)  + 0x80);
    *(f32*)((char*)(arg0)  + 0xc4) = (f32) *(f32*)((char*)(arg0)  + 0x84);
    *(f32*)((char*)(arg0)  + 0xc8) = (f32) *(f32*)((char*)(arg0)  + 0x88);
    *(f32*)((char*)(arg0)  + 0xa0) = (f32) *(f32*)((char*)(arg1)  + 0x80);
    *(f32*)((char*)(arg0)  + 0xa4) = (f32) *(f32*)((char*)(arg1)  + 0x84);
    *(f32*)((char*)(arg0)  + 0xa8) = (f32) *(f32*)((char*)(arg1)  + 0x88);
    temp_f1_9 = *(f32*)((char*)(arg0)  + 0xa0);
    temp_f0_3 = *(f32*)((char*)(arg0)  + 0xa4);
    temp_f2_3 = *(f32*)((char*)(arg0)  + 0xa8);
    var_f4_3 = (temp_f2_3 * temp_f2_3) + ((temp_f1_9 * temp_f1_9) + (temp_f0_3 * temp_f0_3));
    if (var_f4_3 != 0.0f) {
        if (var_f4_3 > 0.0f) {
            temp_f1_10 = __frsqrte(var_f4_3);
            temp_f1_11 = 0.5 * temp_f1_10 * -(((f64) var_f4_3 * (temp_f1_10 * temp_f1_10)) - 3.0);
            temp_f1_12 = 0.5 * temp_f1_11 * -(((f64) var_f4_3 * (temp_f1_11 * temp_f1_11)) - 3.0);
            var_f4_3 = (f32) ((f64) var_f4_3 * (0.5 * temp_f1_12 * -(((f64) var_f4_3 * (temp_f1_12 * temp_f1_12)) - 3.0)));
        } else if (var_f4_3 < 0.0f) {
            var_f4_3 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 4) = var_f4_3;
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
                var_f4_3 = __float_nan;
            }
        }
        var_f5_2 = 1.0f / var_f4_3;
    }
    *(f32*)((char*)(arg0)  + 0xa0) = (f32) (*(f32*)((char*)(arg0)  + 0xa0) * var_f5_2);
    *(f32*)((char*)(arg0)  + 0xa4) = (f32) (*(f32*)((char*)(arg0)  + 0xa4) * var_f5_2);
    var_f4_4 = 0.0f;
    *(f32*)((char*)(arg0)  + 0xa8) = (f32) (*(f32*)((char*)(arg0)  + 0xa8) * var_f5_2);
    *(f32*)((char*)(arg0)  + 0xd0) = (f32) *(f32*)((char*)(arg1)  + 0x90);
    *(f32*)((char*)(arg0)  + 0xd4) = (f32) *(f32*)((char*)(arg1)  + 0x94);
    *(f32*)((char*)(arg0)  + 0xd8) = (f32) *(f32*)((char*)(arg1)  + 0x98);
    temp_f1_13 = *(f32*)((char*)(arg0)  + 0xd0);
    temp_f0_4 = *(f32*)((char*)(arg0)  + 0xd4);
    temp_f2_4 = *(f32*)((char*)(arg0)  + 0xd8);
    var_f5_3 = (temp_f2_4 * temp_f2_4) + ((temp_f1_13 * temp_f1_13) + (temp_f0_4 * temp_f0_4));
    if (var_f5_3 != 0.0f) {
        if (var_f5_3 > 0.0f) {
            temp_f1_14 = __frsqrte(var_f5_3);
            temp_f1_15 = 0.5 * temp_f1_14 * -(((f64) var_f5_3 * (temp_f1_14 * temp_f1_14)) - 3.0);
            temp_f1_16 = 0.5 * temp_f1_15 * -(((f64) var_f5_3 * (temp_f1_15 * temp_f1_15)) - 3.0);
            var_f5_3 = (f32) ((f64) var_f5_3 * (0.5 * temp_f1_16 * -(((f64) var_f5_3 * (temp_f1_16 * temp_f1_16)) - 3.0)));
        } else if (var_f5_3 < 0.0f) {
            var_f5_3 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 0) = var_f5_3;
            temp_r3_4 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
            switch (temp_r3_4) {                    /* switch 4; irregular */
            case 0x7F800000:                        /* switch 4 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                    var_r0_4 = 1;
                } else {
                    var_r0_4 = 2;
                }
                break;
            case 0x0:                               /* switch 4 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                    var_r0_4 = 5;
                } else {
                    var_r0_4 = 3;
                }
                break;
            default:                                /* switch 4 */
                var_r0_4 = 4;
                break;
            }
            if (var_r0_4 == 1) {
                var_f5_3 = __float_nan;
            }
        }
        var_f4_4 = 1.0f / var_f5_3;
    }
    temp_f2_5 = *(f32*)((char*)(arg0)  + 0xd4) * var_f4_4;
    temp_f1_17 = *(f32*)((char*)(arg0)  + 0xd8) * var_f4_4;
    *(f32*)((char*)(arg0)  + 0xd0) = (f32) (*(f32*)((char*)(arg0)  + 0xd0) * var_f4_4);
    *(f32*)((char*)(arg0)  + 0xd4) = temp_f2_5;
    *(f32*)((char*)(arg0)  + 0xd8) = temp_f1_17;
    fn_1_2A04F8(&*( f32 *)((char*)_spbuf32 + 16), (void *)((char*)arg0 + 0x90), temp_f1_17, temp_f2_5);
    temp_r5 = *(u8*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(arg0)  + 0xb0) = *( f32 *)((char*)_spbuf32 + 16);
    temp_f6 = *(f32*)((char*)(arg1)  + 0xc);
    *(f32*)((char*)(arg0)  + 0xb4) = arg_sp24;
    *(f32*)((char*)(arg0)  + 0xb8) = arg_sp28;
    *(u32*)((char*)(arg0)  + 0x20) = temp_r5;
    *(u8*)((char*)(arg0)  + 0x21) = (u8) *(u8*)((char*)(arg1)  + 0x9);
    *(f32*)((char*)(arg0)  + 0x24) = temp_f6;
    temp_f1_18 = *(f32*)((char*)(arg1)  + 0x30) * 1.0f;
    *(f32*)((char*)(arg0)  + 0x28) = (f32) *(f32*)((char*)(arg1)  + 0x10);
    temp_f5 = *(f32*)((char*)(arg1)  + 0x14);
    *(f32*)((char*)(arg0)  + 0x2c) = temp_f5;
    *(f32*)((char*)(arg0)  + 0x30) = (f32) (*(f32*)((char*)(arg1)  + 0x18) * 1.0f);
    temp_f4 = *(f32*)((char*)(arg1)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x34) = (f32) (*(f32*)((char*)(arg1)  + 0x1c) * 1.0f);
    temp_f3 = *(f32*)((char*)(arg1)  + 0x28);
    *(u8*)((char*)(arg0)  + 0x3c) = (u8) *(u8*)((char*)(arg1)  + 0x20);
    temp_f2_6 = *(f32*)((char*)(arg1)  + 0x2c);
    *(u8*)((char*)(arg0)  + 0x3d) = (u8) *(u8*)((char*)(arg1)  + 0x21);
    *(f32*)((char*)(arg0)  + 0x40) = temp_f4;
    *(f32*)((char*)(arg0)  + 0x44) = temp_f3;
    *(f32*)((char*)(arg0)  + 0x48) = temp_f2_6;
    *(f32*)((char*)(arg0)  + 0x4c) = temp_f1_18;
    *(f32*)((char*)(arg0)  + 0x50) = (f32) (*(f32*)((char*)(arg1)  + 0x34) * 1.0f);
    temp_r31 = *(u32*)((char*)(arg0)  + 0x10);
    fn_1_297B50(&*( f32 *)((char*)_spbuf32 + 192), *(void**)((char*)(arg0)  + 0xc), (f32)temp_r5, temp_f1_18, temp_f2_6, temp_f3, temp_f4, temp_f5, temp_f6);
    fn_1_297B50(&*(f32 *)((char *)_spbuf32 + 128), (void *)temp_r31, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_2A0364(&*( f32 *)((char*)_spbuf32 + 96), &*( f32 *)((char*)_spbuf32 + 192), (void *)((char*)arg0 + 0x60));
    fn_1_2A0364(&*( f32 *)((char*)_spbuf32 + 112), &*( f32 *)((char*)_spbuf32 + 128), (void *)((char*)arg0 + 0x70));
    fn_1_2A0400(&*(f32 *)((char *)_spbuf32 + 80), &*(f32 *)((char *)_spbuf32 + 192), (void *)((char *)arg0 + 0xD0), arg_sp88, arg_sp74, arg_sp84, 0.0f, 0.0f);
    fn_1_2A0400(&*(f32 *)((char *)_spbuf32 + 64), &*(f32 *)((char *)_spbuf32 + 192), (void *)((char *)arg0 + 0xA0), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    *(f32*)((char*)(arg0)  + 0x38) = (f32) (((arg_sp88 - arg_sp78) * arg_sp68) + (((*( f32 *)((char*)_spbuf32 + 112) - *( f32 *)((char*)_spbuf32 + 96)) * *( f32 *)((char*)_spbuf32 + 80)) + ((arg_sp84 - arg_sp74) * arg_sp64)));
    fn_1_2A0400(&*(f32 *)((char *)_spbuf32 + 48), &*(f32 *)((char *)_spbuf32 + 192), (void *)((char *)arg0 + 0x80), *(f32 *)((char *)_spbuf32 + 80), arg_sp68, 0.0f, 0.0f, 0.0f);
    temp_f2_7 = arg_sp44 * arg_sp58;
    temp_f1_19 = arg_sp48 * *( f32 *)((char*)_spbuf32 + 64);
    fn_1_2A0400(&*( f32 *)((char*)_spbuf32 + 32), &*( f32 *)((char*)_spbuf32 + 128), (void *)((char*)arg0 + 0xB0), temp_f1_19, temp_f2_7, arg_sp44, *( f32 *)((char*)_spbuf32 + 64), arg_sp48);
    *(f32*)((char*)(arg0)  + 0x54) = (f32) -(f32) fn_800821C8((arg_sp38 * ((*( f32 *)((char*)_spbuf32 + 64) * arg_sp44) - (*( f32 *)((char*)_spbuf32 + 48) * arg_sp54))) + ((*( f32 *)((char*)_spbuf32 + 32) * ((arg_sp54 * arg_sp48) - temp_f2_7)) + (arg_sp34 * ((arg_sp58 * *( f32 *)((char*)_spbuf32 + 48)) - temp_f1_19))), arg_sp58);
}
void * fn_1_2986CC(void *arg0, void*arg1, void *arg2, s32 arg3, s32 arg4) {
    fn_1_29A8AC(arg0, arg1, arg3, arg4, 0x100, 0x2A0);
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3706C;
    *(u8*)((char*)(arg0)  + 0x20) = 0;
    *(u8*)((char*)(arg0)  + 0x21) = 0;
    *(f32*)((char*)(arg0)  + 0x24) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x28) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x2c) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x38) = 0.0f;
    *(u8*)((char*)(arg0)  + 0x3c) = 0;
    *(u8*)((char*)(arg0)  + 0x3d) = 0;
    *(f32*)((char*)(arg0)  + 0x40) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x44) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x48) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x54) = 0.0f;
    fn_80007024((void *)((char*)arg0 + 0x60), &fn_1_25BF20, 0, 0x10, 2);
    fn_80007024((void *)((char*)arg0 + 0x80), &fn_1_25BF20, 0, 0x10, 2);
    fn_1_297EA8(arg0, arg2);
    return arg0;
}

}
