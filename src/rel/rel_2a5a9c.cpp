// REL unit .text 0x2A5A9C..0x2A63B4 (carved from auto/tu_2a5a9c):
// ctor fn_1_2A5A9C / dtor fn_1_2A5AE8 (fn_1_2A4210/fn_1_2A425C
// bases, fn_1_236F64 free); fn_1_2A5B78 sums the two fn_1_290B40
// transforms per entry into *(arg0+0x40) (fn_1_2F1188);
// fn_1_2A5D58 integrator; fn_1_2A62E4 resize via fn_1_2A65BC/
// fn_1_2A63B4.  EQUIVALENT, not matching (docs/EQUIVALENT.md).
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
extern f32 lbl_1_data_37F84;


extern "C" {
void * fn_1_2A5A9C(void *arg0);
void * fn_1_2A5AE8(void *arg0, s16 arg1);
void fn_1_2A5B78(void *arg0, void *arg1);
void fn_1_2A5D58(void *arg0, void *arg1, void *arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12);
void fn_1_2A62E4(void *arg0, u32 arg1);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_2396A0(void* dst, void* src, s32 size);
s32 fn_1_290B40(f32 *, void *, void *, f32 *);
void * fn_1_2A4210(void *arg0);
void * fn_1_2A425C(void *arg0, s16 arg1);
void fn_1_2A42F8(void *arg0, void *arg1);
s32 fn_1_2A6354(void *, s32);
s32 fn_1_2A63B4(s32, s32, s32);
s32 fn_1_2A65BC(s32, s32, void*, s32);
s32 fn_1_2F1188(f32 *);

void * fn_1_2A5A9C(void *arg0) {
    fn_1_2A4210(arg0);
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37F84;
    *(u32*)((char*)(arg0)  + 0x38) = 0;
    *(u32*)((char*)(arg0)  + 0x3c) = 0;
    *(u32*)((char*)(arg0)  + 0x40) = 0;
    return arg0;
}
void * fn_1_2A5AE8(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37F84;
        if ((((void *)((char*)arg0 + 0x38)) != 0) && (((void *)((char*)arg0 + 0x38)) != NULL) && (((void *)((char*)arg0 + 0x38)) != NULL)) {
            fn_1_2A6354((void *)((char*)arg0 + 0x38), 0);
        }
        fn_1_2A425C((void*)(arg0), 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}
void fn_1_2A5B78(void *arg0, void *arg1) {
    f32 _spbuf32[53];
    f32 temp_f10;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    s32 temp_r25;
    s32 var_r26;
    void *temp_r30;
    void *temp_r24;
    void *temp_r3;
    void *temp_r4;
    void *var_r29;

    fn_1_2A62E4((void *)((char*)arg0 + 0x38), *(s32*)((char*)(arg1)  + 0x4));
    temp_r3 = *(void **)((char*)(arg1)  + 0x8);
    var_r26 = 0;
    var_r29 = temp_r3;
    temp_r30 = (void *)((char *)temp_r3 + (*(u32 *)((char *)arg1 + 0x4) << 7));
loop_2:
    if (var_r29 != temp_r30) {
        temp_r24 = (void *)((char*)var_r29 + 0x20);
        temp_r25 = *(u32*)((char*)(*(void**)((char*)(var_r29) + 0x8)) + 0x18);
        fn_1_290B40(&*( f32 *)((char*)_spbuf32 + 48), *(void **)((char *)(*(void **)((char *)var_r29 + 0xC)) + 0x18), temp_r24, (f32 *)0);
        fn_1_290B40(&*( f32 *)((char*)_spbuf32 + 96), (void *)(u32)temp_r25, temp_r24, (f32 *)0);
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 0), &*( f32 *)((char*)_spbuf32 + 96), 0x30);
        temp_f10 = *( f32 *)((char*)_spbuf32 + 0) + *( f32 *)((char*)_spbuf32 + 48);
        temp_f9 = *(f32 *)((char *)_spbuf32 + 4) + *(f32 *)((char *)_spbuf32 + 52);
        temp_f8 = *(f32 *)((char *)_spbuf32 + 8) + *(f32 *)((char *)_spbuf32 + 56);
        temp_f7 = *(f32 *)((char *)_spbuf32 + 16) + *(f32 *)((char *)_spbuf32 + 64);
        temp_f6 = *(f32 *)((char *)_spbuf32 + 20) + *(f32 *)((char *)_spbuf32 + 68);
        temp_f5 = *(f32 *)((char *)_spbuf32 + 24) + *(f32 *)((char *)_spbuf32 + 72);
        temp_f3 = *(f32 *)((char *)_spbuf32 + 36);
        temp_f4 = *(f32 *)((char *)_spbuf32 + 32) + *(f32 *)((char *)_spbuf32 + 80);
        temp_f1 = *(f32 *)((char *)_spbuf32 + 40);
        temp_f2 = temp_f3 + *(f32 *)((char *)_spbuf32 + 84);
        *( f32 *)((char*)_spbuf32 + 0) = temp_f10;
        *(f32 *)((char *)_spbuf32 + 4) = temp_f9;
        *(f32 *)((char *)_spbuf32 + 8) = temp_f8;
        *(f32 *)((char *)_spbuf32 + 16) = temp_f7;
        *(f32 *)((char *)_spbuf32 + 20) = temp_f6;
        *(f32 *)((char *)_spbuf32 + 24) = temp_f5;
        *(f32 *)((char *)_spbuf32 + 32) = temp_f4;
        *(f32 *)((char *)_spbuf32 + 36) = temp_f2;
        *(f32 *)((char *)_spbuf32 + 40) = temp_f1 + *(f32 *)((char *)_spbuf32 + 88);
        fn_1_2396A0(&*( f32 *)((char*)_spbuf32 + 144), &*( f32 *)((char*)_spbuf32 + 0), 0x30);
        temp_r4 = (void *)((char *)(*(void **)((char *)arg0 + 0x40)) + var_r26);
        *(f32*)((char*)(temp_r4)  + 0x0) = *( f32 *)((char*)_spbuf32 + 144);
        *(u32*)((char*)(temp_r4)  + 0x4) = *(u32 *)((char *)_spbuf32 + 148);
        *(u32*)((char*)(temp_r4)  + 0x8) = *(u32 *)((char *)_spbuf32 + 152);
        *(u32*)((char*)(temp_r4)  + 0xc) = *(u32 *)((char *)_spbuf32 + 156);
        *(u32*)((char*)(temp_r4)  + 0x10) = *(u32 *)((char *)_spbuf32 + 160);
        *(u32*)((char*)(temp_r4)  + 0x14) = *(u32 *)((char *)_spbuf32 + 164);
        *(u32*)((char*)(temp_r4)  + 0x18) = *(u32 *)((char *)_spbuf32 + 168);
        *(u32*)((char*)(temp_r4)  + 0x1c) = *(u32 *)((char *)_spbuf32 + 172);
        *(u32*)((char*)(temp_r4)  + 0x20) = *(u32 *)((char *)_spbuf32 + 176);
        *(u32*)((char*)(temp_r4)  + 0x24) = *(u32 *)((char *)_spbuf32 + 180);
        *(u32*)((char*)(temp_r4)  + 0x28) = *(u32 *)((char *)_spbuf32 + 184);
        *(u32*)((char*)(temp_r4)  + 0x2c) = *(u32 *)((char *)_spbuf32 + 188);
        fn_1_2F1188((f32 *)((char *)(*(void **)((char *)arg0 + 0x40)) + var_r26));
        var_r29 = (void *)((char*)(void *)((char*)var_r29 + 0x80));
        var_r26 += 0x30;
        goto loop_2;
    }
    fn_1_2A42F8(arg0, arg1);
}
void fn_1_2A5D58(void *arg0, void *arg1, void *arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 _spbuf32[35];
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f24;
    f32 var_f27;
    f32 var_f5;
    f64 temp_f10_2;
    f64 temp_f10_3;
    f64 temp_f10_4;
    f64 temp_f2_3;
    f64 temp_f2_4;
    f64 temp_f2_5;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f3_3;
    s32 temp_r0;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r8;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r7;
    void *temp_r4;

    temp_r0 = *(u32*)((char*)(arg2)  + 0x70);
    if ((u8) *(f32*)((char*)(arg3)  + 0x14) != 0) {
        var_f1 = 0.0f;
    } else {
        var_f1 = *(f32*)((char*)(arg2)  + 0x60) * *(f32*)((char*)(arg2)  + 0x64);
    }
    var_f0 = *(f32*)((char*)(arg2)  + 0x58) * *(f32*)((char*)(arg2)  + 0x5c);
    if (var_f0 > 0.0f) {
        temp_f3 = __frsqrte(var_f0);
        temp_f3_2 = 0.5 * temp_f3 * -(((f64) var_f0 * (temp_f3 * temp_f3)) - 3.0);
        temp_f3_3 = 0.5 * temp_f3_2 * -(((f64) var_f0 * (temp_f3_2 * temp_f3_2)) - 3.0);
        var_f0 = (f32) ((f64) var_f0 * (0.5 * temp_f3_3 * -(((f64) var_f0 * (temp_f3_3 * temp_f3_3)) - 3.0)));
    } else if (var_f0 < 0.0f) {
        var_f0 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 8) = var_f0;
        temp_r8 = *( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7F800000;
        switch (temp_r8) {                          /* switch 1; irregular */
        case 0x7F800000:                            /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                var_r7 = 1;
            } else {
                var_r7 = 2;
            }
            break;
        case 0x0:                                   /* switch 1 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 8) & 0x7FFFFF) {
                var_r7 = 5;
            } else {
                var_r7 = 3;
            }
            break;
        default:                                    /* switch 1 */
            var_r7 = 4;
            break;
        }
        if (var_r7 == 1) {
            var_f0 = __float_nan;
        }
    }
    temp_f28 = -*(f32*)((char*)(arg3)  + 0x10) / *(f32 *)((char *)(*(void **)((char *)arg1 + 0x34)) + temp_r0 * 4);
    var_f27 = 1.0f;
    temp_r4 = (void *)((char *)(*(void **)((char *)arg1 + 0x40)) + temp_r0 * 0x30);
    temp_f25 = -*(f32*)((char*)(arg3)  + 0x4);
    temp_f23 = -*(f32*)((char*)(arg3)  + 0x0);
    temp_f10 = *(f32*)((char*)(arg2)  + 0x14);
    temp_f2 = -*(f32*)((char*)(arg3)  + 0x8);
    temp_f11 = *(f32*)((char*)(arg2)  + 0x10);
    temp_f13 = 1.0f + var_f1;
    temp_f29 = temp_f28 * temp_f10;
    temp_f24 = temp_f28 * temp_f11;
    temp_f4 = (*(f32*)((char*)(temp_r4)  + 0x24) * temp_f2) + ((*(f32*)((char*)(temp_r4)  + 0x4) * temp_f23) + (*(f32*)((char*)(temp_r4)  + 0x14) * temp_f25));
    temp_f12 = *(f32*)((char*)(arg2)  + 0x18);
    temp_f3_4 = (*(f32*)((char*)(temp_r4)  + 0x20) * temp_f2) + ((*(f32*)((char*)(temp_r4)  + 0x0) * temp_f23) + (*(f32*)((char*)(temp_r4)  + 0x10) * temp_f25));
    temp_f30 = temp_f13 * temp_f29;
    temp_f5 = (*(f32*)((char*)(temp_r4)  + 0x28) * temp_f2) + ((*(f32*)((char*)(temp_r4)  + 0x8) * temp_f23) + (*(f32*)((char*)(temp_r4)  + 0x18) * temp_f25));
    temp_f7 = temp_f4 - temp_f29;
    temp_f23_2 = temp_f28 * temp_f12;
    *( f32 *)((char*)_spbuf32 + 68) = temp_f30;
    temp_f31 = temp_f13 * temp_f24;
    temp_f6 = temp_f3_4 - temp_f24;
    temp_f8 = temp_f5 - temp_f23_2;
    *( f32 *)((char*)_spbuf32 + 64) = temp_f31;
    temp_f29_2 = temp_f13 * temp_f23_2;
    temp_f9 = temp_f30 + (1.0f * temp_f7);
    *( f32 *)((char*)_spbuf32 + 72) = temp_f29_2;
    temp_f23_3 = temp_f31 + (1.0f * temp_f6);
    temp_f22 = temp_f29_2 + (1.0f * temp_f8);
    temp_f1 = (temp_f5 * temp_f12) + ((temp_f3_4 * temp_f11) + (temp_f4 * temp_f10));
    temp_f2_2 = (temp_f22 * temp_f12) + ((temp_f23_3 * temp_f11) + (temp_f9 * temp_f10));
    temp_f24_2 = temp_f23_3 - (temp_f2_2 * temp_f11);
    temp_f25_2 = temp_f9 - (temp_f2_2 * temp_f10);
    temp_f12_2 = temp_f22 - (temp_f2_2 * temp_f12);
    *( f32 *)((char*)_spbuf32 + 48) = temp_f24_2;
    *( f32 *)((char*)_spbuf32 + 52) = temp_f25_2;
    *( f32 *)((char*)_spbuf32 + 56) = temp_f12_2;
    var_f24 = (temp_f12_2 * temp_f12_2) + ((temp_f24_2 * temp_f24_2) + (temp_f25_2 * temp_f25_2));
    if (var_f24 > 0.0f) {
        temp_f10_2 = __frsqrte(var_f24);
        temp_f10_3 = 0.5 * temp_f10_2 * -(((f64) var_f24 * (temp_f10_2 * temp_f10_2)) - 3.0);
        temp_f10_4 = 0.5 * temp_f10_3 * -(((f64) var_f24 * (temp_f10_3 * temp_f10_3)) - 3.0);
        var_f24 = (f32) ((f64) var_f24 * (0.5 * temp_f10_4 * -(((f64) var_f24 * (temp_f10_4 * temp_f10_4)) - 3.0)));
    } else if (var_f24 < 0.0f) {
        var_f24 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 4) = var_f24;
        temp_r4_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7F800000;
        switch (temp_r4_2) {                        /* switch 2; irregular */
        case 0x7F800000:                            /* switch 2 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:                                   /* switch 2 */
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:                                    /* switch 2 */
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f24 = __float_nan;
        }
    }
    if (var_f24 > (var_f0 * temp_f2_2)) {
        temp_f4_2 = temp_f4 - (temp_f1 * *(f32*)((char*)(arg2)  + 0x14));
        temp_f9_2 = temp_f3_4 - (temp_f1 * *(f32*)((char*)(arg2)  + 0x10));
        temp_f5_2 = temp_f5 - (temp_f1 * *(f32*)((char*)(arg2)  + 0x18));
        *( f32 *)((char*)_spbuf32 + 36) = temp_f4_2;
        *( f32 *)((char*)_spbuf32 + 40) = temp_f5_2;
        *( f32 *)((char*)_spbuf32 + 32) = temp_f9_2;
        var_f5 = (temp_f5_2 * temp_f5_2) + ((temp_f9_2 * temp_f9_2) + (temp_f4_2 * temp_f4_2));
        if (var_f5 > 0.0f) {
            temp_f2_3 = __frsqrte(var_f5);
            temp_f2_4 = 0.5 * temp_f2_3 * -(((f64) var_f5 * (temp_f2_3 * temp_f2_3)) - 3.0);
            temp_f2_5 = 0.5 * temp_f2_4 * -(((f64) var_f5 * (temp_f2_4 * temp_f2_4)) - 3.0);
            var_f5 = (f32) ((f64) var_f5 * (0.5 * temp_f2_5 * -(((f64) var_f5 * (temp_f2_5 * temp_f2_5)) - 3.0)));
        } else if (var_f5 < 0.0f) {
            var_f5 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 0) = var_f5;
            temp_r4_3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
            switch (temp_r4_3) {                    /* switch 3; irregular */
            case 0x7F800000:                        /* switch 3 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 2;
                }
                break;
            case 0x0:                               /* switch 3 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                    var_r0_2 = 5;
                } else {
                    var_r0_2 = 3;
                }
                break;
            default:                                /* switch 3 */
                var_r0_2 = 4;
                break;
            }
            if (var_r0_2 == 1) {
                var_f5 = __float_nan;
            }
        }
        var_f27 = (temp_f28 * (var_f0 * temp_f13)) / -((var_f0 * ((*(f32*)((char*)(arg2)  + 0x18) * temp_f8) + ((*(f32*)((char*)(arg2)  + 0x10) * temp_f6) + (*(u32*)((char*)(arg2)  + 0x14) * temp_f7)))) - var_f5);
    }
    *( f32 *)((char*)_spbuf32 + 16) = temp_f31;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f30;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f29_2;
    *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f31 + (var_f27 * temp_f6));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f30 + (var_f27 * temp_f7));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f29_2 + (var_f27 * temp_f8));
}
void fn_1_2A62E4(void *arg0, u32 arg1) {
    f32 _spbuf32[17];
    s32 temp_r6;
    s32 temp_r7;
    u32 temp_r5;

    temp_r5 = *(u32*)((char*)(arg0)  + 0x4);
    if (arg1 > temp_r5) {
        temp_r7 = *(u32*)((char*)(arg0)  + 0x8);
        fn_1_2A65BC(temp_r7 + (temp_r5 * 0x30), arg1 - temp_r5, &*( f32 *)((char*)_spbuf32 + 0), temp_r7);
        return;
    }
    if (arg1 < temp_r5) {
        temp_r6 = *(u32*)((char*)(arg0)  + 0x8);
        fn_1_2A63B4(temp_r6 + (arg1 * 0x30), temp_r6 + (temp_r5 * 0x30), temp_r6);
    }
}

}
