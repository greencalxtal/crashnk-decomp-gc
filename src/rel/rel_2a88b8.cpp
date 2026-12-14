// REL unit .text 0x2A88B8..0x2A8BE4 (carved from auto/tu_2a88b8):
// fn_1_2A88B8 path-compression over both s32 arrays;
// fn_1_2A8954 init (fn_1_2574E0, lbl stamp, fn_1_244A1C,
// per-entry fn_1_2A8670 + fn_1_23A1C8 append); fn_1_2A8A50
// next-component scan.  EQUIVALENT, not matching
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

extern f32 lbl_1_data_38000;
extern f32 lbl_1_data_38004;


extern "C" {
void fn_1_2A88B8(void *arg0);
void fn_1_2A8954(void *arg0, void *arg1, s32 arg2);
s32 fn_1_2A8A50(void *arg0, void *arg1);
void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value);
void fn_1_244A1C(void* arg0_, u32 arg1);
void fn_1_2574E0(void* arg0_, u32 arg1, s32 arg2);
s32 fn_1_2A8670(void *arg0, void*arg1, s32 arg2);

void fn_1_2A88B8(void *arg0) {
    s32 *temp_r4;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 *var_r7;
    s32 *var_r7_2;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 *temp_r6;

    temp_r4 = *(s32 **)((char*)(arg0)  + 0x8);
    var_r7 = temp_r4;
loop_6:
    if (var_r7 != (s32 *)((char *)temp_r4 + (*(u32 *)((char *)arg0 + 0x4) * 4))) {
        if ((s32) *var_r7 >= 0) {
loop_4:
            temp_r5 = *(s32 **)((char*)(arg0)  + 0x8);
            temp_r4_2 = *var_r7 * 4;
            if ((s32) *((s32 *)((char*)temp_r5 + temp_r4_2)) >= 0) {
                *var_r7 = *((s32 *)((char*)temp_r5 + temp_r4_2));
                goto loop_4;
            }
        }
        var_r7 = (s32 *)((char*)(s32 *)((char*)var_r7 + 4));
        goto loop_6;
    }
    var_r7_2 = *(s32 **)((char*)(arg0)  + 0x14);
    temp_r6 = (s32 *)((char *)var_r7_2 + (*(u32 *)((char *)arg0 + 0x10) * 4));
loop_12:
    if (var_r7_2 != temp_r6) {
loop_10:
        temp_r5_2 = *(s32 **)((char*)(arg0)  + 0x8);
        temp_r4_3 = *var_r7_2 * 4;
        if ((s32) *((s32 *)((char*)temp_r5_2 + temp_r4_3)) >= 0) {
            *var_r7_2 = *((s32 *)((char*)temp_r5_2 + temp_r4_3));
            goto loop_10;
        }
        var_r7_2 = (s32 *)((char*)(s32 *)((char*)var_r7_2 + 4));
        goto loop_12;
    }
}
void fn_1_2A8954(void *arg0, void *arg1, s32 arg2) {
    s32 sp8;
    s32 *var_r5;
    void *temp_r30;
    s32 *temp_r4;
    void *temp_r3;
    void *var_r29;

    fn_1_2574E0((void*)(arg2), (s32)(&lbl_1_data_38004), (s32)(&lbl_1_data_38004));
    var_r5 = *(s32 **)((char*)(arg0)  + 0x8);
    temp_r4 = (s32 *)((char *)var_r5 + (*(u32 *)((char *)arg0 + 0x4) * 4));
loop_2:
    if (var_r5 != temp_r4) {
        *var_r5 = lbl_1_data_38000;
        var_r5 = (s32 *)((char*)(s32 *)((char*)var_r5 + 4));
        goto loop_2;
    }
    *(u32*)((char*)(arg0)  + 0x10) = 0;
    fn_1_244A1C((void *)((char*)arg0 + 0xC), (s32)(*(s32*)((char*)(arg1)  + 0x4)));
    temp_r3 = *(void **)((char*)(arg1)  + 0x8);
    var_r29 = temp_r3;
    temp_r30 = (void *)((char *)temp_r3 + (*(u32 *)((char *)arg1 + 0x4) * 8));
loop_5:
    if (var_r29 != temp_r30) {
        sp8 = fn_1_2A8670(arg0, (void *)(u32)*(u32 *)((char *)var_r29 + 0x0), (s32)(*(u32 *)((char *)var_r29 + 0x4)));
        fn_1_23A1C8((void *)((char *)arg0 + 0xC), (s32 *)((char *)(*(void **)((char *)arg0 + 0x14)) + *(u32 *)((char *)arg0 + 0x10) * 4), 1, &sp8);
        var_r29 = (void *)((char*)(void *)((char*)var_r29 + 8));
        goto loop_5;
    }
    fn_1_2A88B8(arg0);
    *(u32*)((char*)(arg0)  + 0x18) = 0;
}
s32 fn_1_2A8A50(void *arg0, void *arg1) {
    s32 spC;
    s32 sp8;
    s32 temp_r29;
    s32 temp_r30;

    temp_r30 = *(u32*)((char*)(arg0)  + 0x10);
    spC = *(u32*)((char*)(arg0)  + 0x18);
loop_9:
    if (spC >= temp_r30) {
        return 0;
    }
    temp_r29 = *(s32 *)((char *)(*(void **)((char *)arg0 + 0x14)) + spC * 4);
    if (temp_r29 >= 0) {
        *(u32*)((char*)(arg1)  + 0x4) = 0;
        fn_1_23A1C8(arg1, (s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + *(u32 *)((char *)arg1 + 0x4) * 4), 1, &spC);
        *(u32*)((char*)(arg0)  + 0x18) = (s32) (spC + 1);
        *(s32 *)((char *)(*(void **)((char *)arg0 + 0x14)) + spC * 4) = -1;
        sp8 = spC + 1;
loop_6:
        if (sp8 < temp_r30) {
            if (temp_r29 == (s32) *(s32 *)((char *)(*(void **)((char *)arg0 + 0x14)) + sp8 * 4)) {
                fn_1_23A1C8(arg1, (s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + *(u32 *)((char *)arg1 + 0x4) * 4), 1, &sp8);
                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x14)) + sp8 * 4) = -1;
            }
            sp8 += 1;
            goto loop_6;
        }
        return 1;
    }
    spC += 1;
    goto loop_9;
}

}
