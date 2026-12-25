// REL unit .text 0x2A468C..0x2A4928 (carved from auto/tu_2a468c):
// fn_1_2A468C negates/swaps the +0x60 rows of the two objects
// linked at arg0+8/+0xC by their +0x18 flag bytes (unset f3/f7
// lanes written as 0.0f); fn_1_2A4838 applies it per 0x80 entry.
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



extern "C" {
void fn_1_2A468C(void *arg0);
void fn_1_2A4838(void*arg0, void *arg1);

// Retail stores an unloaded FPR to the +0x6c/+0x7c words (f3/f7); 0.0f here.
void fn_1_2A468C(void *arg0) {
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    s32 temp_r3;
    void *temp_r4;
    void *temp_r5;

    temp_r4 = *(void **)((char*)(*(void**)((char*)(arg0) + 0x8)) + 0x18);
    temp_r5 = *(void **)((char*)(*(void**)((char*)(arg0) + 0xc)) + 0x18);
    temp_r3 = (s32) ((*(u32*)((char*)(temp_r4)  + 0x18) << 0x18) & 0xC0000000) >> 0x1F;
    if (((s8) temp_r3 != 0) && ((s8) ((s32) ((u32)*(u8*)((char*)(temp_r5)  + 0x18) << 0x18) >> 0x1F) == 0)) {
        *(f32*)((char*)(temp_r5)  + 0x60) = (f32) -*(f32*)((char*)(temp_r5)  + 0x60);
        *(f32*)((char*)(temp_r5)  + 0x64) = (f32) -*(f32*)((char*)(temp_r5)  + 0x64);
        *(f32*)((char*)(temp_r5)  + 0x68) = (f32) -*(f32*)((char*)(temp_r5)  + 0x68);
        *(f32*)((char*)(temp_r5)  + 0x6c) = 0.0f;
        *(f32*)((char*)(temp_r5)  + 0x70) = (f32) -*(f32*)((char*)(temp_r5)  + 0x70);
        *(f32*)((char*)(temp_r5)  + 0x74) = (f32) -*(f32*)((char*)(temp_r5)  + 0x74);
        *(f32*)((char*)(temp_r5)  + 0x78) = (f32) -*(f32*)((char*)(temp_r5)  + 0x78);
        *(f32*)((char*)(temp_r5)  + 0x7c) = 0.0f;
        return;
    }
    if (((s8) temp_r3 == 0) && ((s8) ((s32) ((u32)*(u8*)((char*)(temp_r5)  + 0x18) << 0x18) >> 0x1F) != 0)) {
        *(f32*)((char*)(temp_r4)  + 0x60) = (f32) -*(f32*)((char*)(temp_r4)  + 0x60);
        *(f32*)((char*)(temp_r4)  + 0x64) = (f32) -*(f32*)((char*)(temp_r4)  + 0x64);
        *(f32*)((char*)(temp_r4)  + 0x68) = (f32) -*(f32*)((char*)(temp_r4)  + 0x68);
        *(f32*)((char*)(temp_r4)  + 0x6c) = 0.0f;
        *(f32*)((char*)(temp_r4)  + 0x70) = (f32) -*(f32*)((char*)(temp_r4)  + 0x70);
        *(f32*)((char*)(temp_r4)  + 0x74) = (f32) -*(f32*)((char*)(temp_r4)  + 0x74);
        *(f32*)((char*)(temp_r4)  + 0x78) = (f32) -*(f32*)((char*)(temp_r4)  + 0x78);
        *(f32*)((char*)(temp_r4)  + 0x7c) = 0.0f;
        return;
    }
    if (((s8) temp_r3 == 0) && ((s8) ((s32) ((u32)*(u8*)((char*)(temp_r5)  + 0x18) << 0x18) >> 0x1F) == 0)) {
        temp_f3 = *(f32*)((char*)(temp_r4)  + 0x70);
        temp_f4 = *(f32*)((char*)(temp_r4)  + 0x74);
        temp_f5 = *(f32*)((char*)(temp_r4)  + 0x78);
        temp_f6 = *(f32*)((char*)(temp_r4)  + 0x7c);
        *(f32*)((char*)(temp_r4)  + 0x60) = (f32) -*(f32*)((char*)(temp_r4)  + 0x60);
        *(f32*)((char*)(temp_r4)  + 0x64) = (f32) -*(f32*)((char*)(temp_r4)  + 0x64);
        *(f32*)((char*)(temp_r4)  + 0x68) = (f32) -*(f32*)((char*)(temp_r4)  + 0x68);
        *(f32*)((char*)(temp_r4)  + 0x6c) = 0.0f;
        *(f32*)((char*)(temp_r4)  + 0x70) = (f32) *(f32*)((char*)(temp_r5)  + 0x70);
        *(f32*)((char*)(temp_r4)  + 0x74) = (f32) *(f32*)((char*)(temp_r5)  + 0x74);
        *(f32*)((char*)(temp_r4)  + 0x78) = (f32) *(f32*)((char*)(temp_r5)  + 0x78);
        *(f32*)((char*)(temp_r4)  + 0x7c) = (f32) *(f32*)((char*)(temp_r5)  + 0x7c);
        *(f32*)((char*)(temp_r5)  + 0x60) = (f32) -*(f32*)((char*)(temp_r5)  + 0x60);
        *(f32*)((char*)(temp_r5)  + 0x64) = (f32) -*(f32*)((char*)(temp_r5)  + 0x64);
        *(f32*)((char*)(temp_r5)  + 0x68) = (f32) -*(f32*)((char*)(temp_r5)  + 0x68);
        *(f32*)((char*)(temp_r5)  + 0x6c) = 0.0f;
        *(f32*)((char*)(temp_r5)  + 0x70) = temp_f3;
        *(f32*)((char*)(temp_r5)  + 0x74) = temp_f4;
        *(f32*)((char*)(temp_r5)  + 0x78) = temp_f5;
        *(f32*)((char*)(temp_r5)  + 0x7c) = temp_f6;
    }
}
void fn_1_2A4838(void*arg0, void *arg1) {
    void *temp_r31;
    void *temp_r3;
    void *var_r30;

    temp_r3 = *(void **)((char*)(arg1)  + 0x8);
    var_r30 = temp_r3;
    temp_r31 = (void *)((char *)temp_r3 + (*(u32 *)((char *)arg1 + 0x4) << 7));
loop_2:
    if (var_r30 != temp_r31) {
        fn_1_2A468C(var_r30);
        var_r30 = (void *)((char*)(void *)((char*)var_r30 + 0x80));
        goto loop_2;
    }
}

}
