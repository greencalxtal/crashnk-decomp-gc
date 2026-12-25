// REL unit .text 0x2A16D0..0x2A18FC (carved from auto/tu_2a16d0):
// fn_1_2A16D0 gated fn_1_2A1D28 init on *(arg0+8) and free
// fn_1_236F64(arg0,0x18,0xD) when flag>0; fn_1_2A175C walks the
// fn_1_2A8A50 block calling fn_1_274AA0 per entry then frees via
// fn_1_236D24; fn_1_2A184C BST find/insert (fn_1_2A1DE0 alloc).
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

extern f32 lbl_1_data_37920;


extern "C" {
void * fn_1_2A16D0(void *arg0, s16 arg1);
s32 fn_1_2A175C(void *arg0, void *arg1);
void *fn_1_2A184C(void *arg0, u32 *arg1);
void fn_1_236D24(void *p);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_274AA0(void *list, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
s32 fn_1_2A1D28(void *, void *);
void *fn_1_2A1DE0(void *self, void *out, s32 first, s32 second, void *value);
s32 fn_1_2A85C8(s32, s32);
u8 fn_1_2A8A50(s32, s32 *);
void fn_1_382F8(void* self);

void * fn_1_2A16D0(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        fn_1_2A85C8((s32)(*(s32*)((char*)(arg0)  + 0x14)), 1);
        if ((((void *)((char*)arg0 + 4)) != NULL) && (((void *)((char*)arg0 + 4)) != NULL) && (((void *)((char*)arg0 + 4)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x8) != 0U)) {
            fn_1_2A1D28((void *)((char*)arg0 + 4), *(void **)((char*)arg0 + 8));
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, 0x18, 0xD);
        }
    }
    return arg0;
}
s32 fn_1_2A175C(void *arg0, void *arg1) {
    s32 spBlock[3];
    s32 idx;
    u32 i;
    s32 temp_r7;
    s32 temp_r8;
    s32 w;
    s32 base;

    spBlock[0] = 0;
    spBlock[1] = 0;
    spBlock[2] = 0;
    if (fn_1_2A8A50(*(s32 *)((char *)arg0 + 0x14), spBlock) != 0) {
        fn_1_382F8(arg1);
        idx = 0;
        for (i = 0; i < (u32)spBlock[1]; i++) {
            temp_r7 = *(s32 *)((char *)arg1 + 0x4);
            temp_r8 = *(s32 *)((char *)arg1 + 0x8);
            w = *(s32 *)((char *)(u32)spBlock[2] + idx);
            base = *(s32 *)((char *)(*(void **)((char *)arg0 + 0x0)) + 0x8);
            fn_1_274AA0(arg1, temp_r8 + (temp_r7 << 7), 1, base + (w << 7), temp_r7, temp_r8);
            idx += 4;
        }
        if (spBlock[2] != 0) {
            fn_1_236D24((void *)(u32)spBlock[2]);
        }
        return 1;
    }
    if (spBlock[2] != 0) {
        fn_1_236D24((void *)(u32)spBlock[2]);
    }
    return 0;
}
void *fn_1_2A184C(void *arg0, u32 *arg1) {
    u32 node[2];
    s32 var_r5;
    s32 var_r6;
    void *var_r10;
    void *var_r8;
    void *var_r9;

    var_r9 = (void *)((char *)arg0 + 4);
    var_r8 = NULL;
    var_r5 = 1;
    var_r6 = 1;
    var_r10 = *(void **)((char *)arg0 + 4);
    while (var_r10 != NULL) {
        var_r9 = var_r10;
        if (*arg1 < *(u32 *)((char *)var_r10 + 0xC)) {
            var_r10 = *(void **)((char *)var_r10 + 0x0);
            var_r5 = 1;
        } else {
            var_r8 = var_r10;
            var_r10 = *(void **)((char *)var_r10 + 0x4);
            var_r5 = 0;
            var_r6 = 0;
        }
    }
    if ((var_r8 == NULL) || (*(u32 *)((char *)var_r8 + 0xC) < *arg1)) {
        node[0] = *arg1;
        node[1] = (u32)*(s32 *)(&lbl_1_data_37920);
        return (void *)((char *)fn_1_2A1DE0(arg0, var_r9, var_r5, var_r6, node) + 0xC);
    }
    return (void *)((char *)var_r8 + 0xC);
}

}
