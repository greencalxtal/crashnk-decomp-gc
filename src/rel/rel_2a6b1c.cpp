// REL unit .text 0x2A6B1C..0x2A6D18 (carved from auto/tu_2a6b1c):
// fn_1_2A6B1C flag-bit (1<<arg1) sweep over the 8-byte arg0
// entries calling slot 6 (word>>8, arg1); fn_1_2A6C20 slot-4/
// slot-5 search with recursive fn_1_2A6C20(slot5res, arg1).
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


typedef s32 (*SlotFn_fn_1_2A6B1C_1)(void*, void*, u32, void*);
typedef s32 (*SlotFn_fn_1_2A6C20_1)(void*);
typedef s32 (*SlotFn_fn_1_2A6C20_2)(void*, s32);
typedef s32 (*SlotFn_fn_1_2A6C20_3)(void*, s32);

extern "C" {
s32 fn_1_2A6B1C(void *arg0, s32 arg1, void*arg2);
s32 fn_1_2A6C20(void * *arg0, void * *arg1);
s32 fn_1_232258(void *);

s32 fn_1_2A6B1C(void *arg0, s32 arg1, void*arg2) {
    s32 temp_r28;
    s32 temp_r3_4;
    s32 var_r31;
    u8 temp_r3_2;
    u8 var_r27;
    void **temp_r3_3;
    void *temp_r3;
    void *var_r5;
    void *var_r5_2;

    var_r31 = 0;
    temp_r28 = 1 << arg1;
    var_r27 = 0;
loop_7:
    if (var_r27 == 0) {
        var_r27 = 1;
        temp_r3 = *(void **)((char*)(arg0)  + 0x10);
        var_r5 = temp_r3;
loop_6:
        if (var_r5 != (void *)((char *)temp_r3 + (*(u32 *)((char *)arg0 + 0xC) * 8))) {
            temp_r3_2 = *(u8*)((char*)(var_r5)  + 0x7);
            if (!(temp_r3_2 & temp_r28)) {
                *(u8*)((char*)(var_r5)  + 0x7) = (u8) (temp_r3_2 | temp_r28);
                var_r27 = 0;
                temp_r3_3 = *(void ***)((char*)(var_r5)  + 0x0);
                temp_r3_4 = (((SlotFn_fn_1_2A6B1C_1*)(*(void**)((char*)(*temp_r3_3) + 0)))[6])(temp_r3_3, arg0, (*(u32 *)((char *)var_r5 + 0x4)) >> 8, (void *)(u32)arg1);
                if (temp_r3_4 != 0) {
                    var_r31 = temp_r3_4;
                }
            } else {
                var_r5 = (void *)((char*)(void *)((char*)var_r5 + 8));
                goto loop_6;
            }
        }
        goto loop_7;
    }
    var_r5_2 = *(void **)((char*)(arg0)  + 0x10);
loop_10:
    if (var_r5_2 != (void *) (*(char**)((char*)(arg0)  + 0x10) + (*(u32*)((char*)(arg0)  + 0xc) * 8))) {
        *(u8*)((char*)(var_r5_2)  + 0x7) = (u8) (*(u8*)((char*)(var_r5_2)  + 0x7) & ~(temp_r28 | temp_r28));
        var_r5_2 = (void *)((char*)(void *)((char*)var_r5_2 + 8));
        goto loop_10;
    }
    if (arg1 == 1) {
        fn_1_232258((void *)((char*)arg0 + 8));
    }
    return var_r31;
}
s32 fn_1_2A6C20(void * *arg0, void * *arg1) {
    s32 var_r31;

    if (arg0 == arg1) {
        return 1;
    }
    var_r31 = 0;
loop_7:
    if (var_r31 >= (((SlotFn_fn_1_2A6C20_1*)(*(void**)((char*)(*arg0) + 0)))[4])(arg0)) {
        return 0;
    }
    if ((((SlotFn_fn_1_2A6C20_2*)(*(void**)((char*)(*arg0) + 0)))[5])(arg0, var_r31) != 0U) {
        s32 slotRes = (((SlotFn_fn_1_2A6C20_3*)(*(void**)((char*)(*arg0) + 0)))[5])(arg0, var_r31);
        if (fn_1_2A6C20((void **)(u32)slotRes, arg1) == 1) {
            return 1;
        }
    }
    var_r31 += 1;
    goto loop_7;
}

}
