// REL unit .text 0x2AAA98..0x2AAAF54 (carved from auto/tu_2aaa98):
// fn_1_2AAA98 wrap loop (fn_1_2AA8D8/8E0, fn_1_264330/
// fn_1_265CB8, fabsf/floor/ceil, slot-12); fn_1_2AAC60
// fn_1_27B30C probe; fn_1_2AACD0 slot-8 + fn_1_2A52FC;
// fn_1_2AAD44 setter; fn_1_2AADA4 kind factory (allocs +
// fn_1_2A519C/fn_1_2A4210/fn_1_2A5A9C/fn_1_2A1F60 ctors).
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
static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern "C" {
extern char lbl_1_data_37C24;

typedef void (*SlotFn_fn_1_2AAA98_1)(void*, void*, void*);
typedef f32 (*SlotFn_fn_1_2AACD0_1)(void *);
typedef s32 (*SlotFn_fn_1_2AAD44_1)(void*, s32);

extern "C" {
void fn_1_2AAA98(void *arg0, void *arg1, s32 arg2);
s32 fn_1_2AAC60(void *arg0, s32 arg1);
void fn_1_2AACD0(void *arg0);
void fn_1_2AAD44(void *arg0, void* *arg1);
void fn_1_2AADA4(void *arg0, s32 arg1);
void* fn_1_236D64(u32 arg0, int align);
void *fn_1_264330(void *arg0);
double floor(double x);
double ceil(double x);
void fn_1_265CB8(void* arg0_, void* arg1_);
s32 fn_1_27B204(u32, s32);
s32 fn_1_27B270();
void * fn_1_27B300(void *);
void* fn_1_27B30C(void* self);
void * fn_1_2A1F60(void *arg0);
void * fn_1_2A4210(void *arg0);
void * fn_1_2A519C(void *arg0);
void fn_1_2A52FC(void *arg0, void *arg1, f32 farg0);
void * fn_1_2A5A9C(void *arg0);
s32 fn_1_2AA8D8(void* list);
s32 fn_1_2AA8E0(void *arg0, s32 arg1);
s32 fn_1_2AB768(void *);

void fn_1_2AAA98(void *arg0, void *arg1, s32 arg2) {
    f32 sp1C;
    s32 sp18;
    s32 sp10;
    f32 spC;
    s32 sp8;
    f32 var_f1;
    f32 var_f30;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r29;

    var_r28 = 0;
    *(f32 *)((char *)arg0 + 0x64) = (f32)((*(f32 *)((char *)arg1 + 0x0) - *(f32 *)((char *)arg0 + 0x58)) + (*(f32 *)((char *)arg1 + 0x4) - *(f32 *)((char *)arg0 + 0x5C)));
loop_2:
    if (var_r28 < fn_1_2AA8D8(arg0)) {
        fn_1_2AA8E0(arg0, var_r28);
        fn_1_2AA8E0(arg0, var_r28);
        var_r28 += 1;
        goto loop_2;
    }
    fn_1_265CB8(fn_1_264330(arg0), (void *)0);
    var_r28_2 = 0;
    *(f32*)((char*)(arg0)  + 0x64) = (f32) (*(f32*)((char*)(arg0)  + 0x64) / (f32) arg2);
loop_10:
    if (var_r28_2 < arg2) {
        var_r29 = *(u32*)((char*)(arg0)  + 0x58);
        var_f30 = *(f32*)((char*)(arg0)  + 0x5c) + *(f32*)((char*)(arg0)  + 0x64);
        0.0f;
        if ((f32) fabsf(var_f30) == 1.0f) {
            if (var_f30 > 0.0f) {
                var_f1 = (f32) floor(var_f30);
            } else {
                var_f1 = (f32) ceil(var_f30);
            }
            var_f30 -= var_f1;
            var_r29 += (s32) var_f1;
        }
        sp1C = var_f30;
        sp8 = var_r29;
        spC = sp1C;
        sp18 = var_r29;(((SlotFn_fn_1_2AAA98_1*)(*(void**)((char*)(arg0) + 0)))[12])(&sp10, arg0, &sp8);
        var_r28_2 += 1;
        goto loop_10;
    }
    fn_1_2AB768(arg0);
}
s32 fn_1_2AAC60(void *arg0, s32 arg1) {
    if ((u32) *(u32*)((char*)(arg0)  + 0x70) != 0U) {
        fn_1_27B270();
        fn_1_27B204((s32)(*(s32*)((char*)(arg0)  + 0x70)), arg1);
        return *(s32 *)((char *)fn_1_27B30C(*(void **)((char *)arg0 + 0x70)) + 0x4) != 0;
    }
    return 0;
}
void fn_1_2AACD0(void *arg0) {
    f32 temp_f31;

    if (((u32) *(u32*)((char*)(arg0)  + 0x7c) != 0U) && ((u32) *(u32*)((char*)(arg0)  + 0x70) != 0U)) {
        temp_f31 = (((SlotFn_fn_1_2AACD0_1 *)(*(void **)arg0))[8])(arg0);
        fn_1_2A52FC(*(void**)((char*)(arg0)  + 0x7c), fn_1_27B300(*(void **)((char *)arg0 + 0x70)), temp_f31);
    }
}
void fn_1_2AAD44(void *arg0, void* *arg1) {
    void **temp_r3;
    s32 temp_cr0_eq;

    if (arg1 != NULL) {
        temp_r3 = *(void* **)((char*)(arg0)  + 0x7c);
        temp_cr0_eq = temp_r3 == NULL;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            (((SlotFn_fn_1_2AAD44_1*)(*(void**)((char*)(*temp_r3) + 0)))[2])(*temp_r3, 1);
        }
        *(void**)((char*)(arg0)  + 0x7c) = arg1;
    }
}
void fn_1_2AADA4(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *var_r0;

    var_r0 = NULL;
    switch (arg1) {                                 /* irregular */
    case 0:
        temp_r3 = fn_1_236D64(0x28, 0xD);
        *(u32*)((char*)(temp_r3)  + 0x4) = 0x28;
        if (temp_r3 != NULL) {
            fn_1_2A519C(temp_r3);
            *(void**)((char*)(temp_r3)  + 0x0) = &lbl_1_data_37C24;
        }
        var_r0 = temp_r3;
        break;
    case 1:
        temp_r3_2 = fn_1_236D64(0x38, 0xD);
        *(u32*)((char*)(temp_r3_2)  + 0x4) = 0x38;
        if (temp_r3_2 != NULL) {
            fn_1_2A4210(temp_r3_2);
        }
        var_r0 = temp_r3_2;
        break;
    case 2:
        temp_r3_3 = fn_1_236D64(0x44, 0xD);
        *(u32*)((char*)(temp_r3_3)  + 0x4) = 0x44;
        if (temp_r3_3 != NULL) {
            fn_1_2A5A9C(temp_r3_3);
        }
        var_r0 = temp_r3_3;
        break;
    case 3:
        temp_r3_4 = fn_1_236D64(0x34, 0xD);
        *(u32*)((char*)(temp_r3_4)  + 0x4) = 0x34;
        if (temp_r3_4 != NULL) {
            fn_1_2A1F60(temp_r3_4);
        }
        var_r0 = temp_r3_4;
        break;
    }
    fn_1_2AAD44(arg0, (void **)var_r0);
}

}
}
