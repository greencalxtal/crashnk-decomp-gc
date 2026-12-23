// REL unit .text 0x29AA24..0x29B01C (carved from auto/tu_29aa24):
// fn_1_29AA24 gated blends over the +0x34 array via
// fn_1_297B50/fn_1_2A0364/fn_1_2A0400; fn_1_29AF44 ctor
// (fn_1_29A8AC forward, stamp, two fn_80007024 arrays, field
// inits, slot-0x34 call).  EQUIVALENT, not matching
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
extern f32 lbl_1_data_37384;

typedef void (*SlotFn_fn_1_29AF44_1)(void*, s32, f32);

extern "C" {
void fn_1_29AA24(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 arg_sp24, f32 arg_sp28, f32 arg_sp34, f32 arg_sp38, f32 arg_sp44, f32 arg_sp48, f32 arg_sp54, f32 arg_sp58);
void * fn_1_29AF44(void *arg0, void*arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_1_25BF20(void* p);
void fn_1_25BF24(void);
void fn_1_297B50(void *arg0, void *arg1, f32 arg_sp1C, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C, s32 arg_sp94, s32 arg_sp98, s32 arg_sp9C, s32 arg_spA0, s32 arg_spA4, s32 arg_spA8, s32 arg_spAC, s32 arg_spB0, s32 arg_spB4, s32 arg_spB8, s32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8);
void * fn_1_29A8AC(void *arg0, u32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5);
s32 fn_1_2A0400(f32 *, void*, void *, f32, f32, f32, f32, f32);
s32 fn_1_2A04F8(f32 *, void *, f32, f32);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
f64 fn_800821C8(f32 y, f32 x);

void fn_1_29AA24(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 arg_sp24, f32 arg_sp28, f32 arg_sp34, f32 arg_sp38, f32 arg_sp44, f32 arg_sp48, f32 arg_sp54, f32 arg_sp58) {
    f32 _spbuf32[57];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_5;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 var_f3;
    f32 var_f4;
    f32 var_f4_2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f1_8;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r28;
    void *var_r29;
    void *var_r30;
    void *var_r31;

    *(f32*)((char*)(arg0)  + 0x80) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    var_r31 = arg1;
    var_r30 = arg0;
    *(f32*)((char*)(arg0)  + 0x84) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    var_r29 = arg0;
    var_r28 = 0;
    *(f32*)((char*)(arg0)  + 0x20) = (f32) *(f32*)((char*)(arg1)  + 0x20);
    *(f32*)((char*)(arg0)  + 0x24) = (f32) *(f32*)((char*)(arg1)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x28) = (f32) *(f32*)((char*)(arg1)  + 0x28);
    *(f32*)((char*)(arg0)  + 0x30) = (f32) *(f32*)((char*)(arg1)  + 0x30);
    *(f32*)((char*)(arg0)  + 0x34) = (f32) *(f32*)((char*)(arg1)  + 0x34);
    *(f32*)((char*)(arg0)  + 0x38) = (f32) *(f32*)((char*)(arg1)  + 0x38);
    *(f32*)((char*)(arg0)  + 0x40) = (f32) *(f32*)((char*)(arg1)  + 0x40);
    *(f32*)((char*)(arg0)  + 0x44) = (f32) *(f32*)((char*)(arg1)  + 0x44);
    *(f32*)((char*)(arg0)  + 0x48) = (f32) *(f32*)((char*)(arg1)  + 0x48);
    *(f32*)((char*)(arg0)  + 0x50) = (f32) *(f32*)((char*)(arg1)  + 0x50);
    *(f32*)((char*)(arg0)  + 0x54) = (f32) *(f32*)((char*)(arg1)  + 0x54);
    *(f32*)((char*)(arg0)  + 0x58) = (f32) *(f32*)((char*)(arg1)  + 0x58);
    *(u8*)((char*)(arg0)  + 0x88) = (u8) *(u8*)((char*)(arg1)  + 0x8);
    *(u8*)((char*)(arg0)  + 0x89) = (u8) *(u8*)((char*)(arg1)  + 0x9);
    *(f32*)((char*)(arg0)  + 0x8c) = (f32) *(f32*)((char*)(arg1)  + 0xc);
    *(f32*)((char*)(arg0)  + 0x90) = (f32) *(f32*)((char*)(arg1)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x94) = (f32) *(f32*)((char*)(arg1)  + 0x14);
    *(f32*)((char*)(arg0)  + 0x98) = (f32) *(f32*)((char*)(arg1)  + 0x18);
    *(f32*)((char*)(arg0)  + 0x9c) = (f32) *(f32*)((char*)(arg1)  + 0x1c);
    do {
        temp_f1 = *(f32*)((char*)(var_r31)  + 0x60);
        temp_f0 = *(f32*)((char*)(var_r31)  + 0x64);
        temp_f2 = *(f32*)((char*)(var_r31)  + 0x68);
        var_f4 = (temp_f2 * temp_f2) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0));
        if (var_f4 > 0.0f) {
            temp_f1_2 = __frsqrte(var_f4);
            temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
            temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0);
            var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0)));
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
        if (var_f4 != 0.0f) {
            *(f32*)((char*)(var_r30)  + 0x60) = (f32) *(f32*)((char*)(var_r31)  + 0x60);
            *(f32*)((char*)(var_r30)  + 0x64) = (f32) *(f32*)((char*)(var_r31)  + 0x64);
            var_f3 = 0.0f;
            *(f32*)((char*)(var_r30)  + 0x68) = (f32) *(f32*)((char*)(var_r31)  + 0x68);
            temp_f1_5 = *(f32*)((char*)(var_r30)  + 0x60);
            temp_f0_2 = *(f32*)((char*)(var_r30)  + 0x64);
            temp_f2_2 = *(f32*)((char*)(var_r30)  + 0x68);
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
                    *( f32 *)((char*)_spbuf32 + 0) = var_f4_2;
                    temp_r3_2 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
                    switch (temp_r3_2) {            /* switch 2; irregular */
                    case 0x7F800000:                /* switch 2 */
                        if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                            var_r0_2 = 1;
                        } else {
                            var_r0_2 = 2;
                        }
                        break;
                    case 0x0:                       /* switch 2 */
                        if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                            var_r0_2 = 5;
                        } else {
                            var_r0_2 = 3;
                        }
                        break;
                    default:                        /* switch 2 */
                        var_r0_2 = 4;
                        break;
                    }
                    if (var_r0_2 == 1) {
                        var_f4_2 = __float_nan;
                    }
                }
                var_f3 = 1.0f / var_f4_2;
            }
            *(f32*)((char*)(var_r30)  + 0x60) = (f32) (*(f32*)((char*)(var_r30)  + 0x60) * var_f3);
            *(f32*)((char*)(var_r30)  + 0x64) = (f32) (*(f32*)((char*)(var_r30)  + 0x64) * var_f3);
            *(f32*)((char*)(var_r30)  + 0x68) = (f32) (*(f32*)((char*)(var_r30)  + 0x68) * var_f3);
        } else {
            fn_1_2A04F8(&*(f32 *)((char *)_spbuf32 + 16), (void *)((char *)var_r29 + 0x30), 0.0f, 0.0f);
            *(f32*)((char*)(var_r30)  + 0x60) = *( f32 *)((char*)_spbuf32 + 16);
            *(f32*)((char*)(var_r30)  + 0x64) = arg_sp24;
            *(f32*)((char*)(var_r30)  + 0x68) = arg_sp28;
        }
        var_r28 += 1;
        var_r30 = (void *)((char*)(void *)((char*)var_r30 + 0x10));
        var_r29 = (void *)((char*)(void *)((char*)var_r29 + 0x20));
        var_r31 = (void *)((char*)(void *)((char*)var_r31 + 0x10));
    } while (var_r28 < 2);
    temp_r28 = *(u32*)((char*)(arg0)  + 0x10);
    fn_1_297B50(&*(f32 *)((char *)_spbuf32 + 160), *(void **)((char *)arg0 + 0xc), 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_297B50(&*(f32 *)((char *)_spbuf32 + 96), (void *)temp_r28, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_2A0400(&*(f32 *)((char *)_spbuf32 + 64), (void *)((char *)_spbuf32 + 160), (void *)((char *)arg0 + 0x30), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_2A0400(&*(f32 *)((char *)_spbuf32 + 80), (void *)((char *)_spbuf32 + 96), (void *)((char *)arg0 + 0x50), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_2A0400(&*(f32 *)((char *)_spbuf32 + 48), (void *)((char *)_spbuf32 + 160), (void *)((char *)arg0 + 0x60), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    temp_f2_3 = arg_sp54 * arg_sp48;
    temp_f1_9 = arg_sp58 * *( f32 *)((char*)_spbuf32 + 48);
    fn_1_2A0400(&*( f32 *)((char*)_spbuf32 + 32), &*( f32 *)((char*)_spbuf32 + 96), (void *)((char*)arg0 + 0x70), temp_f1_9, temp_f2_3, arg_sp54, *( f32 *)((char*)_spbuf32 + 48), arg_sp58);
    temp_f3 = (*( f32 *)((char*)_spbuf32 + 32) * ((arg_sp44 * arg_sp58) - temp_f2_3)) + (arg_sp34 * ((arg_sp48 * *( f32 *)((char*)_spbuf32 + 64)) - temp_f1_9));
    temp_f2_4 = (f32) fn_800821C8((arg_sp38 * ((*( f32 *)((char*)_spbuf32 + 48) * arg_sp54) - (*( f32 *)((char*)_spbuf32 + 64) * arg_sp44))) + temp_f3, temp_f3);
    if (temp_f2_4 < 0.0f) {
        temp_f1_10 = *(f32*)((char*)(arg0)  + 0xa0);
        if ((temp_f1_10 > 0.0f) && ((temp_f1_10 - temp_f2_4) > 3.1415927f)) {
            *(f32*)((char*)(arg0)  + 0xa0) = (f32) (6.2831855f + temp_f2_4);
        }
    }
    if (temp_f2_4 > 0.0f) {
        temp_f1_11 = *(f32*)((char*)(arg0)  + 0xa0);
        if ((temp_f1_11 < 0.0f) && ((temp_f2_4 - temp_f1_11) > 3.1415927f)) {
            *(f32*)((char*)(arg0)  + 0xa0) = (f32) (temp_f2_4 - 6.2831855f);
        }
    }
}
void * fn_1_29AF44(void *arg0, void*arg1, s32 arg2, s32 arg3, s32 arg4) {
    fn_1_29A8AC(arg0, (u32)arg1, (void *)arg3, (void *)arg4, (void *)0x100, 0x3A0);
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37384;
    fn_80007024((void *)((char*)arg0 + 0x20), &fn_1_25BF24, 0, 0x20, 2);
    fn_80007024((void *)((char*)arg0 + 0x60), &fn_1_25BF20, 0, 0x10, 2);
    *(u8*)((char*)(arg0)  + 0x88) = 0;
    *(u8*)((char*)(arg0)  + 0x89) = 0;
    *(f32*)((char*)(arg0)  + 0x8c) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x90) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x94) = 1.0f;
    *(f32*)((char*)(arg0)  + 0xa0) = 0.0f;(((SlotFn_fn_1_29AF44_1*)(*(void**)((char*)(arg0) + 0)))[13])(arg0, arg2, 0.0f);
    return arg0;
}

}
