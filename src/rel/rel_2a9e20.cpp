// REL unit .text 0x2A9E20..0x2A9F60 (carved from auto/tu_2a9e20):
// fn_1_2A9E20 resize (fn_1_274AA0 grow with stamp buffer,
// fn_1_2A9EDC shrink); fn_1_2A9EDC erase-range over the
// 0x80-byte entries (structCopy + field copies, slot-2 sweep).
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
static inline void structCopy(void *dst, void *src, s32 n) { s32 i; for (i = 0; i < n; i += 4) { *(u32 *)((char *)dst + i) = *(u32 *)((char *)src + i); } }

extern char lbl_1_data_3CF0;
extern char lbl_1_data_3D14[];

typedef void (*SlotFn_fn_1_2A9EDC_1)(void*, s32);

extern "C" {
void fn_1_2A9E20(void *arg0, u32 arg1, void*arg2, void*arg3);
void * fn_1_2A9EDC(void *arg0, void *arg1, void *arg2);
void fn_1_274AA0(void *list, void *end, s32 count, void *stamp, s32 byte);

void fn_1_2A9E20(void *arg0, u32 arg1, void*arg2, void*arg3) {
    f32 _spbuf32[44];
    s32 temp_r5;
    u32 temp_r6;

    temp_r6 = *(u32*)((char*)(arg0)  + 0x4);
    if (arg1 > temp_r6) {
        *( void* *)((char*)_spbuf32 + 0) = &lbl_1_data_3CF0;
        *( void* *)((char*)_spbuf32 + 0) = &lbl_1_data_3D14;
        *( f32 *)((char*)_spbuf32 + 8) = 0;
        *( f32 *)((char*)_spbuf32 + 12) = 0;
        *( f32 *)((char*)_spbuf32 + 80) = 0;
        *( f32 *)((char*)_spbuf32 + 104) = -1;
        *( f32 *)((char*)_spbuf32 + 108) = -1;
        fn_1_274AA0(arg0, (void *)((char *)(*(void **)((char *)arg0 + 0x8)) + (temp_r6 << 7)), (s32)(arg1 - temp_r6), (void *)_spbuf32, -1);
        *( void* *)((char*)_spbuf32 + 0) = &lbl_1_data_3D14;
        *( void* *)((char*)_spbuf32 + 0) = &lbl_1_data_3CF0;
        return;
    }
    if (arg1 < temp_r6) {
        temp_r5 = *(u32*)((char*)(arg0)  + 0x8);
        fn_1_2A9EDC(arg0, (void *)((char *)(u32)temp_r5 + (arg1 << 7)), (void *)((char *)(u32)temp_r5 + (temp_r6 << 7)));
    }
}
void * fn_1_2A9EDC(void *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    s32 temp_r6;
    u32 temp_r28;
    u32 var_ctr;
    void **var_r27;
    void *var_r4;
    void *var_r5;

    if (arg1 == arg2) {
        return arg1;
    }
    temp_r28 = (u32)*(void **)((char *)arg0 + 0x8) + (*(u32 *)((char *)arg0 + 0x4) << 7);
    temp_r6 = (s32)((temp_r28 - (u32)arg2) / 128);
    if (temp_r6 != 0) {
        var_r4 = arg2;
        var_r5 = arg1;
        var_ctr = ((temp_r28 + 0x7F - (u32)var_r4) >> 7);
        if ((u32)var_r4 < temp_r28) {
            do {
                *(u32*)((char*)(var_r5)  + 0x4) = (s32) *(u32*)((char*)(var_r4)  + 0x4);
                structCopy(var_r5, var_r4, 8);
                *(f32*)((char*)(var_r5)  + 0x10) = (f32) *(f32*)((char*)(var_r4)  + 0x10);
                *(f32*)((char*)(var_r5)  + 0x14) = (f32) *(f32*)((char*)(var_r4)  + 0x14);
                *(f32*)((char*)(var_r5)  + 0x18) = (f32) *(f32*)((char*)(var_r4)  + 0x18);
                *(f32*)((char*)(var_r5)  + 0x1c) = (f32) *(f32*)((char*)(var_r4)  + 0x1c);
                *(f32*)((char*)(var_r5)  + 0x20) = (f32) *(f32*)((char*)(var_r4)  + 0x20);
                *(f32*)((char*)(var_r5)  + 0x24) = (f32) *(f32*)((char*)(var_r4)  + 0x24);
                *(f32*)((char*)(var_r5)  + 0x28) = (f32) *(f32*)((char*)(var_r4)  + 0x28);
                *(f32*)((char*)(var_r5)  + 0x2c) = (f32) *(f32*)((char*)(var_r4)  + 0x2c);
                *(f32*)((char*)(var_r5)  + 0x30) = (f32) *(f32*)((char*)(var_r4)  + 0x30);
                *(f32*)((char*)(var_r5)  + 0x34) = (f32) *(f32*)((char*)(var_r4)  + 0x34);
                *(f32*)((char*)(var_r5)  + 0x38) = (f32) *(f32*)((char*)(var_r4)  + 0x38);
                *(f32*)((char*)(var_r5)  + 0x3c) = (f32) *(f32*)((char*)(var_r4)  + 0x3c);
                *(f32*)((char*)(var_r5)  + 0x40) = (f32) *(f32*)((char*)(var_r4)  + 0x40);
                *(f32*)((char*)(var_r5)  + 0x44) = (f32) *(f32*)((char*)(var_r4)  + 0x44);
                *(f32*)((char*)(var_r5)  + 0x48) = (f32) *(f32*)((char*)(var_r4)  + 0x48);
                *(f32*)((char*)(var_r5)  + 0x4c) = (f32) *(f32*)((char*)(var_r4)  + 0x4c);
                *(u8*)((char*)(var_r5)  + 0x50) = (u8) *(u8*)((char*)(var_r4)  + 0x50);
                *(f32*)((char*)(var_r5)  + 0x54) = (f32) *(f32*)((char*)(var_r4)  + 0x54);
                *(f32*)((char*)(var_r5)  + 0x58) = (f32) *(f32*)((char*)(var_r4)  + 0x58);
                *(f32*)((char*)(var_r5)  + 0x5c) = (f32) *(f32*)((char*)(var_r4)  + 0x5c);
                *(f32*)((char*)(var_r5)  + 0x60) = (f32) *(f32*)((char*)(var_r4)  + 0x60);
                *(f32*)((char*)(var_r5)  + 0x64) = (f32) *(f32*)((char*)(var_r4)  + 0x64);
                *(u32*)((char*)(var_r5)  + 0x68) = (s32) *(u32*)((char*)(var_r4)  + 0x68);
                *(u32*)((char*)(var_r5)  + 0x6c) = (s32) *(u32*)((char*)(var_r4)  + 0x6c);
                temp_r0 = *(u32*)((char*)(var_r4)  + 0x70);
                var_r4 = (void *)((char*)(void *)((char*)var_r4 + 0x80));
                *(u32*)((char*)(var_r5)  + 0x70) = temp_r0;
                var_r5 = (void *)((char*)(void *)((char*)var_r5 + 0x80));
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
    }
    var_r27 = (void **)((char *)arg1 + (temp_r6 << 7));
loop_7:
    if ((u32)var_r27 < temp_r28) {
        (((SlotFn_fn_1_2A9EDC_1*)(*(void**)((char*)(*var_r27) + 0)))[2])(var_r27, -1);
        var_r27 = (void **)((char*)(void **)((char*)var_r27 + 0x80));
        goto loop_7;
    }
    *(u32 *)((char *)arg0 + 0x4) = *(u32 *)((char *)arg0 + 0x4) - ((s32)((u32)arg2 - (u32)arg1) / 128);
    return arg1;
}

}
