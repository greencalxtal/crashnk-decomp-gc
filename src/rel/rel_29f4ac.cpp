// REL unit .text 0x29F4AC..0x29F8B8 (carved from auto/tu_29f4ac):
// fn_1_29F4AC builds two matrix slots via fn_1_297B50, normalises
// arg4/arg5 vec3s (frsqrte), cross-multiplies them into arg0
// fields and writes the fn_1_2A0464 transforms.  EQUIVALENT, not
// matching (docs/EQUIVALENT.md).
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


extern "C" {
void fn_1_29F4AC(void *arg0, void *arg1, s32 arg2, s32 arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
void fn_1_297B50(void *arg0, void *arg1, f32 arg_sp1C, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C, s32 arg_sp94, s32 arg_sp98, s32 arg_sp9C, s32 arg_spA0, s32 arg_spA4, s32 arg_spA8, s32 arg_spAC, s32 arg_spB0, s32 arg_spB4, s32 arg_spB8, s32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8);
s32 fn_1_2A0384(void *, void*, s32);
s32 fn_1_2A0464(void *, void *, void *);

void fn_1_29F4AC(void *arg0, void *arg1, s32 arg2, s32 arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 _spbuf32[49];
    f32 temp_f1_7;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f4;
    f32 var_f5;
    f32 var_f8;
    f32 var_f9;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f1_6;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    void *temp_r28;
    void *temp_r29;

    temp_r28 = arg8;
    fn_1_297B50(&*(f32 *)((char *)_spbuf32 + 128), arg1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, (s32)(u32)arg5, (s32)(u32)arg6, (s32)(u32)arg7, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_297B50(&*(f32 *)((char *)_spbuf32 + 64), (void *)(u32)arg2, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    temp_f5 = *(f32*)((char*)(arg4)  + 0x0);
    temp_f4 = *(f32*)((char*)(arg4)  + 0x4);
    temp_f3 = *(f32*)((char*)(arg4)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 52) = temp_f4;
    var_f8 = 0.0f;
    *( f32 *)((char*)_spbuf32 + 48) = temp_f5;
    temp_r29 = (void *)((char*)arg0 + 0x40);
    *( f32 *)((char*)_spbuf32 + 56) = temp_f3;
    var_f4 = (temp_f3 * temp_f3) + ((temp_f5 * temp_f5) + (temp_f4 * temp_f4));
    if (var_f4 != 0.0f) {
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
            switch (temp_r3) {                      /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if (*( s32* )&*( f32 *)((char*)_spbuf32 + 4) & 0x7FFFFF) {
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
        var_f8 = 1.0f / var_f4;
    }
    temp_f5_2 = *(f32*)((char*)(arg5)  + 0x0);
    temp_f4_2 = *(f32*)((char*)(arg5)  + 0x4);
    temp_f3_2 = *(f32*)((char*)(arg5)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 32) = temp_f5_2;
    var_f9 = 0.0f;
    var_f5 = (temp_f3_2 * temp_f3_2) + ((temp_f5_2 * temp_f5_2) + (temp_f4_2 * temp_f4_2));
    *( f32 *)((char*)_spbuf32 + 52) *= var_f8;
    *( f32 *)((char*)_spbuf32 + 56) *= var_f8;
    *( f32 *)((char*)_spbuf32 + 48) *= var_f8;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f4_2;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f3_2;
    if (var_f5 != 0.0f) {
        if (var_f5 > 0.0f) {
            temp_f1_4 = __frsqrte(var_f5);
            temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) var_f5 * (temp_f1_4 * temp_f1_4)) - 3.0);
            temp_f1_6 = 0.5 * temp_f1_5 * -(((f64) var_f5 * (temp_f1_5 * temp_f1_5)) - 3.0);
            var_f5 = (f32) ((f64) var_f5 * (0.5 * temp_f1_6 * -(((f64) var_f5 * (temp_f1_6 * temp_f1_6)) - 3.0)));
        } else if (var_f5 < 0.0f) {
            var_f5 = __float_nan;
        } else {
            *( f32 *)((char*)_spbuf32 + 0) = var_f5;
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
                var_f5 = __float_nan;
            }
        }
        var_f9 = 1.0f / var_f5;
    }
    temp_f7 = *( f32 *)((char*)_spbuf32 + 36) * var_f9;
    temp_f6 = *( f32 *)((char*)_spbuf32 + 40) * var_f9;
    temp_f2 = *( f32 *)((char*)_spbuf32 + 32) * var_f9;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f2;
    temp_f1_7 = temp_f6 * *( f32 *)((char*)_spbuf32 + 48);
    temp_f5_3 = (*( f32 *)((char*)_spbuf32 + 52) * temp_f6) - (temp_f7 * *( f32 *)((char*)_spbuf32 + 56));
    *( f32 *)((char*)_spbuf32 + 36) = temp_f7;
    temp_f4_3 = (*( f32 *)((char*)_spbuf32 + 56) * temp_f2) - temp_f1_7;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f6;
    temp_f3_3 = (*( f32 *)((char*)_spbuf32 + 48) * temp_f7) - (temp_f2 * *( f32 *)((char*)_spbuf32 + 52));
    *( f32 *)((char*)_spbuf32 + 16) = temp_f5_3;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f4_3;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f3_3;
    fn_1_2A0464(arg0, &*( f32 *)((char*)_spbuf32 + 128), &*( f32 *)((char*)_spbuf32 + 48));
    fn_1_2A0464((void *)((char*)arg0 + 0x10), &*( f32 *)((char*)_spbuf32 + 128), &*( f32 *)((char*)_spbuf32 + 16));
    fn_1_2A0464((void *)((char*)arg0 + 0x20), &*( f32 *)((char*)_spbuf32 + 128), &*( f32 *)((char*)_spbuf32 + 32));
    fn_1_2A0384((void *)((char*)arg0 + 0x30), &*( f32 *)((char*)_spbuf32 + 128), arg3);
    fn_1_2A0464(temp_r29, &*( f32 *)((char*)_spbuf32 + 64), &*( f32 *)((char*)_spbuf32 + 48));
    fn_1_2A0464((void *)((char*)temp_r29 + 0x10), &*( f32 *)((char*)_spbuf32 + 64), &*( f32 *)((char*)_spbuf32 + 16));
    fn_1_2A0464((void *)((char*)temp_r29 + 0x20), &*( f32 *)((char*)_spbuf32 + 64), &*( f32 *)((char*)_spbuf32 + 32));
    fn_1_2A0384((void *)((char*)temp_r29 + 0x30), &*( f32 *)((char*)_spbuf32 + 64), arg3);
    *(u8*)((char*)(arg0)  + 0x80) = 1;
    *(f32*)((char*)(arg0)  + 0x84) = (f32) *(f32*)((char*)(arg6)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x88) = (f32) *(f32*)((char*)(arg6)  + 0x4);
    *(u8*)((char*)(arg0)  + 0x98) = 1;
    *(f32*)((char*)(arg0)  + 0x9c) = (f32) *(f32*)((char*)(arg7)  + 0x0);
    *(f32*)((char*)(arg0)  + 0xa0) = (f32) *(f32*)((char*)(arg7)  + 0x4);
    *(u8*)((char*)(arg0)  + 0xb0) = 1;
    *(f32*)((char*)(arg0)  + 0xb4) = (f32) *(f32*)((char*)(temp_r28)  + 0x0);
    *(f32*)((char*)(arg0)  + 0xb8) = (f32) *(f32*)((char*)(temp_r28)  + 0x4);
}

}
