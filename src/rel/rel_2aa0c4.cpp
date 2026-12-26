// REL unit .text 0x2AA0C4..0x2AA3D8 (carved from auto/tu_2aa0c4):
// ctor fn_1_2AA0C4 (fn_1_2349E8 base, stamp, rodata floats,
// ceil-derived fields, fn_1_2AADA4(arg0,3), allocs at +0x54/
// +0x84 via fn_1_236D64 + fn_1_296174/fn_1_2610DC, fn_1_2AA680).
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

extern f32 lbl_1_data_38124;
extern f32 lbl_1_rodata_1C108;
extern f32 lbl_1_rodata_1C10C;
extern f32 lbl_1_rodata_1C110;
extern f32 lbl_1_rodata_1C11C;
extern f32 lbl_1_rodata_1C120;


extern "C" {
void * fn_1_2AA0C4(void *arg0);
void fn_1_2349E8(char* self);
void* fn_1_236D64(u32 arg0, int align);
void* fn_1_2610DC(void* arg0_, f32 farg0, f32 farg1);
void * fn_1_296174(void *arg0);
void fn_1_2AA680(void* obj, void* arg);
void fn_1_2AADA4(void *a, s32 b);
double ceil(double x);

void * fn_1_2AA0C4(void *arg0) {
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_r5;
    void *temp_r3;
    void *temp_r3_2;

    fn_1_2349E8((char *)arg0);
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_38124;
    *(u8*)((char*)(arg0)  + 0x14) = 1;
    *(f32 *)((char *)arg0 + 0x20) = lbl_1_rodata_1C108;
    *(f32 *)((char *)arg0 + 0x24) = lbl_1_rodata_1C10C;
    *(f32 *)((char *)arg0 + 0x28) = lbl_1_rodata_1C108;
    *(f32*)((char*)(arg0)  + 0x2c) = 0.0f;
    *(u32*)((char*)(arg0)  + 0x30) = 0;
    *(u32*)((char*)(arg0)  + 0x34) = 0;
    *(u32*)((char*)(arg0)  + 0x38) = 0;
    *(u32*)((char*)(arg0)  + 0x3c) = 0;
    *(u32*)((char*)(arg0)  + 0x40) = 0;
    *(u32*)((char*)(arg0)  + 0x44) = 0;
    *(u32*)((char*)(arg0)  + 0x48) = 0;
    *(u32*)((char*)(arg0)  + 0x4c) = 0;
    *(u32*)((char*)(arg0)  + 0x50) = 0;
    temp_f2 = (f32)ceil(*(f64 *)&lbl_1_rodata_1C110);
    temp_f2_2 = 0.0f - temp_f2;
    *(f32*)((char*)(arg0)  + 0x5c) = temp_f2_2;
    temp_r5 = (s32) temp_f2;
    *(u32*)((char*)(arg0)  + 0x58) = temp_r5;
    *(u32*)((char*)(arg0)  + 0x6c) = 0;
    *(u32*)((char*)(arg0)  + 0x70) = 0;
    *(u32*)((char*)(arg0)  + 0x74) = 0;
    *(u32*)((char*)(arg0)  + 0x78) = 0;
    *(u32*)((char*)(arg0)  + 0x7c) = 0;
    *(f32*)((char*)(arg0)  + 0x88) = 1.5f;
    fn_1_2AADA4(arg0, 3);
    temp_r3 = fn_1_236D64(0x24, 0x10);
    *(u32*)((char*)(temp_r3)  + 0x4) = 0x24;
    if (temp_r3 != NULL) {
        fn_1_296174(temp_r3);
    }
    *(void**)((char*)(arg0)  + 0x54) = temp_r3;
    temp_r3_2 = fn_1_236D64(0x38, 0x11);
    *(u32*)((char*)(temp_r3_2)  + 0x4) = 0x38;
    if (temp_r3_2 != NULL) {
        fn_1_2610DC(temp_r3_2, lbl_1_rodata_1C11C, lbl_1_rodata_1C120);
    }
    *(void**)((char*)(arg0)  + 0x84) = temp_r3_2;
    fn_1_2AA680((void*)(arg0), *(void**)((char*)(arg0)  + 0x84));
    return arg0;
}

}
