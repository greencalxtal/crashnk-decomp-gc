// REL unit .text 0x29D298..0x29DB98 (carved from auto/tu_29d298):
// fn_1_29D298 inverse-rotation build (frsqrte normalise, axis
// select by max component); fn_1_29D604 sin-weighted blend of
// arg1/arg2 vec4s into arg0.  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).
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
extern f32 lbl_1_rodata_1B7A0;
extern f32 lbl_1_rodata_1B7B0;


extern "C" double sin(double x);

extern "C" {
void fn_1_29D298(void *arg0, void *arg1, void*arg2, void*arg3, void*arg4, void*arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void fn_1_29D604(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8);
f64 fn_80082188(f32 x);

void fn_1_29D298(void *arg0, void *arg1, void*arg2, void*arg3, void*arg4, void*arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 _cspbuf32[19];
    s32 sp28;
    s32 sp24;
    s32 sp20;
    f32 sp1C;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f6;
    f32 var_f6_2;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f1_6;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r12;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r0;
    s32 var_r8;
    s32 var_r9;
    void *temp_r4;
    void *temp_r6_2;
    void *temp_r8;

    temp_f2 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f3 = *(f32*)((char*)(arg1)  + 0x14);
    temp_f4 = *(f32*)((char*)(arg1)  + 0x28);
    temp_f5 = temp_f4 + (temp_f2 + temp_f3);
    if (temp_f5 > 0.0f) {
        var_f6 = 1.0f + temp_f5;
        if (var_f6 > 0.0f) {
            temp_f1 = __frsqrte(var_f6);
            temp_f1_2 = 0.5 * temp_f1 * -(((f64) var_f6 * (temp_f1 * temp_f1)) - 3.0);
            temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f6 * (temp_f1_2 * temp_f1_2)) - 3.0);
            var_f6 = (f32) ((f64) var_f6 * (0.5 * temp_f1_3 * -(((f64) var_f6 * (temp_f1_3 * temp_f1_3)) - 3.0)));
        } else if (var_f6 < 0.0f) {
            var_f6 = __float_nan;
        } else {
            spC = var_f6;
            temp_r5 = *( s32* )&spC & 0x7F800000;
            switch (temp_r5) {                      /* switch 1; irregular */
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
                var_f6 = __float_nan;
            }
        }
        temp_f7 = 0.5f / var_f6;
        *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f7 * (*(f32*)((char*)(arg1)  + 0x18) - *(f32*)((char*)(arg1)  + 0x24)));
        *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f7 * (*(f32*)((char*)(arg1)  + 0x20) - *(f32 *)((char *)arg1 + 0x8)));
        *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f7 * (*(f32 *)((char *)arg1 + 0x4) - *(f32*)((char*)(arg1)  + 0x10)));
        *(f32*)((char*)(arg0)  + 0xc) = (f32) (0.5f * var_f6);
        return;
    }
    var_r8 = 0;
    sp20 = *(f32*)((char*)&(lbl_1_rodata_1B7A0)  + 0x0);
    sp24 = *(f32*)((char*)&(lbl_1_rodata_1B7A0)  + 0x4);
    sp28 = *(f32*)((char*)&(lbl_1_rodata_1B7A0)  + 0x8);
    if (temp_f3 > temp_f2) {
        var_r8 = 1;
    }
    if (temp_f4 > *(f32 *)((char *)arg1 + var_r8 * 0x14)) {
        var_r8 = 2;
    }
    temp_r5_2 = var_r8 * 4;
    temp_r6 = (&sp20)[var_r8];
    temp_r8 = (void *)((char*)arg1 + (var_r8 * 0x10));
    temp_r0 = temp_r6 * 4;
    temp_r12 = (&sp20)[temp_r6];
    temp_r6_2 = (void *)((char*)arg1 + (temp_r6 * 0x10));
    temp_r7 = temp_r12 * 4;
    temp_r4 = (void *)((char*)arg1 + (temp_r12 * 0x10));
    var_f6_2 = 1.0f + (*(f32 *)((char *)temp_r8 + temp_r5_2) - (*(f32 *)((char *)temp_r6_2 + temp_r0) + *(f32 *)((char *)temp_r4 + temp_r7)));
    if (var_f6_2 > 0.0f) {
        temp_f1_4 = __frsqrte(var_f6_2);
        temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) var_f6_2 * (temp_f1_4 * temp_f1_4)) - 3.0);
        temp_f1_6 = 0.5 * temp_f1_5 * -(((f64) var_f6_2 * (temp_f1_5 * temp_f1_5)) - 3.0);
        var_f6_2 = (f32) ((f64) var_f6_2 * (0.5 * temp_f1_6 * -(((f64) var_f6_2 * (temp_f1_6 * temp_f1_6)) - 3.0)));
    } else if (var_f6_2 < 0.0f) {
        var_f6_2 = __float_nan;
    } else {
        sp8 = var_f6_2;
        temp_r10 = *( s32* )&sp8 & 0x7F800000;
        switch (temp_r10) {                         /* switch 2; irregular */
        case 0x7F800000:                            /* switch 2 */
            if (*( s32* )&sp8 & 0x7FFFFF) {
                var_r9 = 1;
            } else {
                var_r9 = 2;
            }
            break;
        case 0x0:                                   /* switch 2 */
            if (*( s32* )&sp8 & 0x7FFFFF) {
                var_r9 = 5;
            } else {
                var_r9 = 3;
            }
            break;
        default:                                    /* switch 2 */
            var_r9 = 4;
            break;
        }
        if (var_r9 == 1) {
            var_f6_2 = __float_nan;
        }
    }
    temp_f7_2 = 0.5f / var_f6_2;
    (&*( f32 *)((char*)_cspbuf32 + 0)[0])[var_r8] = 0.5f * var_f6_2;
    sp1C = temp_f7_2 * (*(f32 *)((char *)temp_r6_2 + temp_r7) - *(f32 *)((char *)temp_r4 + temp_r0));
    (&*( f32 *)((char*)_cspbuf32 + 0)[0])[temp_r6] = temp_f7_2 * (*(f32 *)((char *)temp_r8 + temp_r0) + *(f32 *)((char *)temp_r6_2 + temp_r5_2));
    (&*( f32 *)((char*)_cspbuf32 + 0)[0])[temp_r12] = temp_f7_2 * (*(f32 *)((char *)temp_r8 + temp_r7) + *(f32 *)((char *)temp_r4 + temp_r5_2));
    *(f32 *)((char *)arg0 + 0x0) = *(f32 *)((char *)_cspbuf32 + 0);
    *(f32*)((char*)(arg0)  + 0x4) = *( f32 *)((char*)_cspbuf32 + 4);
    *(f32*)((char*)(arg0)  + 0x8) = *( f32 *)((char*)_cspbuf32 + 8);
    *(f32*)((char*)(arg0)  + 0xc) = sp1C;
}
void fn_1_29D604(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f1_5;
    f32 temp_f1_9;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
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
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 var_f29;
    f32 var_f31;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f5;
    f64 temp_f1_10;
    f64 temp_f1_11;
    f64 temp_f1_12;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f1_8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;

    temp_f4 = *(f32*)((char*)(arg1)  + 0x4);
    temp_f6 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f8 = *(f32*)((char*)(arg1)  + 0x8);
    temp_f9 = *(f32*)((char*)(arg1)  + 0xc);
    var_f31 = 1.0f;
    temp_f1 = (temp_f9 * *(f32*)((char*)(arg2)  + 0xc)) + ((temp_f8 * *(f32*)((char*)(arg2)  + 0x8)) + ((temp_f6 * *(f32*)((char*)(arg2)  + 0x0)) + (temp_f4 * *(f32*)((char*)(arg2)  + 0x4))));
    var_f29 = temp_f1;
    if (temp_f1 < 0.0f) {
        var_f29 = -temp_f1;
        var_f31 = -1.0f;
    }
    if (var_f29 < 0.999f) {
        temp_f4_2 = (f32) fn_80082188(var_f29);
        var_f5 = -((var_f29 * var_f29) - 1.0f);
        if (var_f5 > 0.0f) {
            temp_f1_2 = __frsqrte(var_f5);
            temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f5 * (temp_f1_2 * temp_f1_2)) - 3.0);
            temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f5 * (temp_f1_3 * temp_f1_3)) - 3.0);
            var_f5 = (f32) ((f64) var_f5 * (0.5 * temp_f1_4 * -(((f64) var_f5 * (temp_f1_4 * temp_f1_4)) - 3.0)));
        } else if (var_f5 < 0.0f) {
            var_f5 = __float_nan;
        } else {
            sp10 = var_f5;
            temp_r3 = *( s32* )&sp10 & 0x7F800000;
            switch (temp_r3) {                      /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if (*( s32* )&sp10 & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if (*( s32* )&sp10 & 0x7FFFFF) {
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
                var_f5 = __float_nan;
            }
        }
        temp_f29 = farg0 * temp_f4_2;
        temp_f30 = 1.0f / var_f5;
        temp_f29_2 = temp_f30 * (f32)sin((double)(temp_f4_2 - temp_f29));
        temp_f4_3 = (f32)sin((double)temp_f29);
        *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f29_2 * *(f32*)((char*)(arg1)  + 0x0));
        *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f29_2 * *(f32*)((char*)(arg1)  + 0x4));
        *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f29_2 * *(f32*)((char*)(arg1)  + 0x8));
        *(f32*)((char*)(arg0)  + 0xc) = (f32) (temp_f29_2 * *(f32*)((char*)(arg1)  + 0xc));
        temp_f8_2 = temp_f30 * temp_f4_3 * var_f31;
        *(f32*)((char*)(arg0)  + 0x0) = (f32) ((temp_f8_2 * *(f32*)((char*)(arg2)  + 0x0)) + *(f32*)((char*)(arg0)  + 0x0));
        *(f32*)((char*)(arg0)  + 0x4) = (f32) ((temp_f8_2 * *(f32*)((char*)(arg2)  + 0x4)) + *(f32*)((char*)(arg0)  + 0x4));
        *(f32*)((char*)(arg0)  + 0x8) = (f32) ((temp_f8_2 * *(f32*)((char*)(arg2)  + 0x8)) + *(f32*)((char*)(arg0)  + 0x8));
        *(f32*)((char*)(arg0)  + 0xc) = (f32) ((temp_f8_2 * *(f32*)((char*)(arg2)  + 0xc)) + *(f32*)((char*)(arg0)  + 0xc));
        temp_f2 = *(f32*)((char*)(arg0)  + 0x0);
        temp_f1_5 = *(f32*)((char*)(arg0)  + 0x4);
        temp_f3 = *(f32*)((char*)(arg0)  + 0x8);
        temp_f4_4 = *(f32*)((char*)(arg0)  + 0xc);
        var_f4 = (temp_f4_4 * temp_f4_4) + ((temp_f3 * temp_f3) + ((temp_f2 * temp_f2) + (temp_f1_5 * temp_f1_5)));
        if (var_f4 > 0.0f) {
            temp_f1_6 = __frsqrte(var_f4);
            temp_f1_7 = 0.5 * temp_f1_6 * -(((f64) var_f4 * (temp_f1_6 * temp_f1_6)) - 3.0);
            temp_f1_8 = 0.5 * temp_f1_7 * -(((f64) var_f4 * (temp_f1_7 * temp_f1_7)) - 3.0);
            var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_8 * -(((f64) var_f4 * (temp_f1_8 * temp_f1_8)) - 3.0)));
        } else if (var_f4 < 0.0f) {
            var_f4 = __float_nan;
        } else {
            spC = var_f4;
            temp_r3_2 = *( s32* )&spC & 0x7F800000;
            switch (temp_r3_2) {                    /* switch 2; irregular */
            case 0x7F800000:                        /* switch 2 */
                if (*( s32* )&spC & 0x7FFFFF) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 2;
                }
                break;
            case 0x0:                               /* switch 2 */
                if (*( s32* )&spC & 0x7FFFFF) {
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
        temp_f4_5 = 1.0f / var_f4;
        *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f4_5 * *(f32*)((char*)(arg0)  + 0x0));
        *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f4_5 * *(f32*)((char*)(arg0)  + 0x4));
        *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f4_5 * *(f32*)((char*)(arg0)  + 0x8));
        *(f32*)((char*)(arg0)  + 0xc) = (f32) (temp_f4_5 * *(f32*)((char*)(arg0)  + 0xc));
        return;
    }
    temp_f10 = farg0 * var_f31;
    temp_f11 = 1.0f - farg0;
    *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f11 * temp_f6);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f11 * temp_f4);
    *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f11 * temp_f8);
    *(f32*)((char*)(arg0)  + 0xc) = (f32) (temp_f11 * temp_f9);
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((temp_f10 * *(f32*)((char*)(arg2)  + 0x0)) + *(f32*)((char*)(arg0)  + 0x0));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((temp_f10 * *(f32*)((char*)(arg2)  + 0x4)) + *(f32*)((char*)(arg0)  + 0x4));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((temp_f10 * *(f32*)((char*)(arg2)  + 0x8)) + *(f32*)((char*)(arg0)  + 0x8));
    *(f32*)((char*)(arg0)  + 0xc) = (f32) ((temp_f10 * *(f32*)((char*)(arg2)  + 0xc)) + *(f32*)((char*)(arg0)  + 0xc));
    temp_f2_2 = *(f32*)((char*)(arg0)  + 0x0);
    temp_f1_9 = *(f32*)((char*)(arg0)  + 0x4);
    temp_f3_2 = *(f32*)((char*)(arg0)  + 0x8);
    temp_f4_6 = *(f32*)((char*)(arg0)  + 0xc);
    var_f4_2 = (temp_f4_6 * temp_f4_6) + ((temp_f3_2 * temp_f3_2) + ((temp_f2_2 * temp_f2_2) + (temp_f1_9 * temp_f1_9)));
    if (var_f4_2 > 0.0f) {
        temp_f1_10 = __frsqrte(var_f4_2);
        temp_f1_11 = 0.5 * temp_f1_10 * -(((f64) var_f4_2 * (temp_f1_10 * temp_f1_10)) - 3.0);
        temp_f1_12 = 0.5 * temp_f1_11 * -(((f64) var_f4_2 * (temp_f1_11 * temp_f1_11)) - 3.0);
        var_f4_2 = (f32) ((f64) var_f4_2 * (0.5 * temp_f1_12 * -(((f64) var_f4_2 * (temp_f1_12 * temp_f1_12)) - 3.0)));
    } else if (var_f4_2 < 0.0f) {
        var_f4_2 = __float_nan;
    } else {
        sp8 = var_f4_2;
        temp_r3_3 = *( s32* )&sp8 & 0x7F800000;
        switch (temp_r3_3) {                        /* switch 3; irregular */
        case 0x7F800000:                            /* switch 3 */
            if (*( s32* )&sp8 & 0x7FFFFF) {
                var_r0_3 = 1;
            } else {
                var_r0_3 = 2;
            }
            break;
        case 0x0:                                   /* switch 3 */
            if (*( s32* )&sp8 & 0x7FFFFF) {
                var_r0_3 = 5;
            } else {
                var_r0_3 = 3;
            }
            break;
        default:                                    /* switch 3 */
            var_r0_3 = 4;
            break;
        }
        if (var_r0_3 == 1) {
            var_f4_2 = __float_nan;
        }
    }
    temp_f4_7 = 1.0f / var_f4_2;
    *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f4_7 * *(f32*)((char*)(arg0)  + 0x0));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f4_7 * *(f32*)((char*)(arg0)  + 0x4));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f4_7 * *(f32*)((char*)(arg0)  + 0x8));
    *(f32*)((char*)(arg0)  + 0xc) = (f32) (temp_f4_7 * *(f32*)((char*)(arg0)  + 0xc));
}

}
