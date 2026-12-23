// REL unit .text 0x2AA3D8..0x2AA8AC (carved from auto/tu_2aa3d8):
// dtor fn_1_2AA3D8 (slot-3/2 broadcasts, fn_1_236D24 frees,
// fn_1_236F64(arg0,+4,0xD)); add-if-absent fn_1_2AA5AC/
// fn_1_2AA680 (fn_1_23A1C8 append, fn_1_231E50 insert);
// erase fn_1_2AA754/fn_1_2AA7FC (fn_1_25AE08, fn_1_97CE0).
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

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4;
extern f32 lbl_1_data_38124;
extern char lbl_1_data_3CF0;

typedef void (*SlotFn_fn_1_2AA3D8_1)(void*);
typedef void (*SlotFn_fn_1_2AA3D8_2)(void*, s32);
typedef s32 (*SlotFn_fn_1_2AA3D8_3)(void*, s32);
typedef void (*SlotFn_fn_1_2AA3D8_4)(void*, s32);

extern "C" {
void * fn_1_2AA3D8(void *arg0, s16 arg1);
void * fn_1_2AA5AC(void *arg0, void *arg1);
void * fn_1_2AA680(void *arg0, void *arg1);
void fn_1_2AA754(void *arg0, void *arg1);
void fn_1_2AA7FC(void *arg0, void *arg1);
void fn_1_231E50(void* self, void* end, int one, void** item);
void fn_1_2321F8(void* self, int zero);
void fn_1_236D24(void *p);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value);
void* fn_1_25AE08(void* arg0_, void* arg1_);
s32 fn_1_2A6B1C(void *arg0, s32 arg1, void*arg2);
s32 fn_1_2A6C20(void * *arg0, void * *arg1);
u32* fn_1_97CE0(void* self, u32* elem);

void * fn_1_2AA3D8(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;

    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_38124;(((SlotFn_fn_1_2AA3D8_1*)(*(void**)((char*)(arg0) + 0)))[3])(&lbl_1_data_38124);
        fn_1_2A6B1C(arg0, 1, (void *)0);
        temp_r3 = *(void ***)((char*)(arg0)  + 0x54);
        if (temp_r3 != NULL) {
            (((SlotFn_fn_1_2AA3D8_2*)(*(void**)((char*)(*temp_r3) + 0)))[2])(*temp_r3, 1);
        }
        temp_r3_2 = *(void ***)((char*)(arg0)  + 0x7c);
        if (temp_r3_2 != NULL) {
            (((SlotFn_fn_1_2AA3D8_3*)(*(void**)((char*)(*temp_r3_2) + 0)))[2])(*temp_r3_2, 1);
        }
        temp_r3_3 = *(void ***)((char*)(arg0)  + 0x84);
        if (temp_r3_3 != NULL) {
            (((SlotFn_fn_1_2AA3D8_4*)(*(void**)((char*)(*temp_r3_3) + 0)))[2])(*temp_r3_3, 1);
        }
        if ((((void *)((char*)arg0 + 0x48)) != NULL) && (((void *)((char*)arg0 + 0x48)) != NULL) && (((void *)((char*)arg0 + 0x48)) != NULL) && (((void *)((char*)arg0 + 0x48)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x50) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x50));
        }
        if ((((void *)((char*)arg0 + 0x3C)) != NULL) && (((void *)((char*)arg0 + 0x3C)) != NULL) && (((void *)((char*)arg0 + 0x3C)) != NULL) && (((void *)((char*)arg0 + 0x3C)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x44) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x44));
        }
        if ((((void *)((char*)arg0 + 0x30)) != NULL) && (((void *)((char*)arg0 + 0x30)) != NULL) && (((void *)((char*)arg0 + 0x30)) != NULL) && (((void *)((char*)arg0 + 0x30)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x38) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x38));
        }
        temp_cr0_eq = arg0 == NULL;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33EC4;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33E84;
                fn_1_2A6B1C(arg0, 1, (void *)0);
                if ((((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL)) {
                    fn_1_2321F8((void *)((char*)arg0 + 8), 0);
                }
                if (arg0 != NULL) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}
void * fn_1_2AA5AC(void *arg0, void *arg1) {
    f32 _cspbuf32[17];
    s32 sp10;
    void *spC;
    void *sp8;
    u32 *var_r3;
    u32 *temp_r5;

    sp8 = arg1;
    var_r3 = *(u32 **)((char*)(arg0)  + 0x44);
    temp_r5 = var_r3 + (*(u32*)((char*)(arg0)  + 0x40) * 4);
loop_2:
    if ((var_r3 != temp_r5) && (*var_r3 != (u32)arg1)) {
        var_r3 = (u32 *)((char*)(u32 *)((char*)var_r3 + 4));
        goto loop_2;
    }
    if (var_r3 == temp_r5) {
        fn_1_23A1C8((void *)((char *)arg0 + 0x3C), (s32 *)temp_r5, 1, (s32 *)&sp8);
        if (fn_1_2A6C20((void **)sp8, (void **)arg0) == 0) {
            sp10 = (sp10 & ~0xFFFFFF00) | 0x100;
            spC = arg0;
            *(u8 *)((char *)&sp10 + 3) = 0;
            fn_1_231E50((void *)((char *)sp8 + 8), (void *)((char *)(*(void **)((char *)sp8 + 0x10)) + *(u32 *)((char *)sp8 + 0xC) * 8), 1, (void **)&spC);
        }
    }
    return sp8;
}
void * fn_1_2AA680(void *arg0, void *arg1) {
    f32 _cspbuf32[17];
    s32 sp10;
    void *spC;
    void *sp8;
    u32 *var_r3;
    u32 *temp_r5;

    sp8 = arg1;
    var_r3 = *(u32 **)((char*)(arg0)  + 0x50);
    temp_r5 = var_r3 + (*(u32*)((char*)(arg0)  + 0x4c) * 4);
loop_2:
    if ((var_r3 != temp_r5) && (*var_r3 != (u32)arg1)) {
        var_r3 = (u32 *)((char*)(u32 *)((char*)var_r3 + 4));
        goto loop_2;
    }
    if (var_r3 == temp_r5) {
        fn_1_23A1C8((void *)((char *)arg0 + 0x48), (s32 *)temp_r5, 1, (s32 *)&sp8);
        if (fn_1_2A6C20((void **)sp8, (void **)arg0) == 0) {
            sp10 = (sp10 & ~0xFFFFFF00) | 0x200;
            spC = arg0;
            *(u8 *)((char *)&sp10 + 3) = 0;
            fn_1_231E50((void *)((char *)sp8 + 8), (void *)((char *)(*(void **)((char *)sp8 + 0x10)) + *(u32 *)((char *)sp8 + 0xC) * 8), 1, (void **)&spC);
        }
    }
    return sp8;
}
void fn_1_2AA754(void *arg0, void *arg1) {
    u32 *var_r4;
    u32 *var_r4_2;
    u32 *temp_r3;

    var_r4 = *(u32 **)((char*)(arg0)  + 0x44);
    temp_r3 = (u32 *)((char *)var_r4 + (*(u32 *)((char *)arg0 + 0x40) * 4));
loop_2:
    if ((var_r4 != temp_r3) && (*var_r4 != (u32)arg1)) {
        var_r4 = (u32 *)((char*)(u32 *)((char*)var_r4 + 4));
        goto loop_2;
    }
    fn_1_25AE08((void *)((char *)arg0 + 0x3C), (void *)temp_r3);
    var_r4_2 = *(u32 **)((char*)(arg1)  + 0x10);
loop_8:
    if (var_r4_2 < (u32 *)((char *)(*(void **)((char *)arg1 + 0x10)) + *(u32 *)((char *)arg1 + 0xC) * 8)) {
        if (*var_r4_2 == (u32)arg0) {
            var_r4_2 = fn_1_97CE0((void *)((char *)arg1 + 8), var_r4_2);
        } else {
            var_r4_2 = (u32 *)((char*)(u32 *)((char*)var_r4_2 + 8));
        }
        goto loop_8;
    }
}
void fn_1_2AA7FC(void *arg0, void *arg1) {
    u32 *var_r4;
    u32 *var_r4_2;
    u32 *temp_r3;

    var_r4 = *(u32 **)((char*)(arg0)  + 0x50);
    temp_r3 = (u32 *)((char *)var_r4 + (*(u32 *)((char *)arg0 + 0x4C) * 4));
loop_2:
    if ((var_r4 != temp_r3) && (*var_r4 != (u32)arg1)) {
        var_r4 = (u32 *)((char*)(u32 *)((char*)var_r4 + 4));
        goto loop_2;
    }
    fn_1_25AE08((void *)((char *)arg0 + 0x48), (void *)temp_r3);
    var_r4_2 = *(u32 **)((char*)(arg1)  + 0x10);
loop_8:
    if (var_r4_2 < (u32 *)((char *)(*(void **)((char *)arg1 + 0x10)) + *(u32 *)((char *)arg1 + 0xC) * 8)) {
        if (*var_r4_2 == (u32)arg0) {
            var_r4_2 = fn_1_97CE0((void *)((char *)arg1 + 8), var_r4_2);
        } else {
            var_r4_2 = (u32 *)((char*)(u32 *)((char*)var_r4_2 + 8));
        }
        goto loop_8;
    }
}

}
