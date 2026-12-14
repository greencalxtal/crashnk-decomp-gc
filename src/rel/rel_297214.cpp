// REL unit .text 0x297214..0x297258 (carved from auto/tu_297214):
// fn_1_297214 copies eight floats from arg1 (+0x0/+0x4 to
// +0x40/+0x44, +0x10..0x28 to +0x20..0x38) into arg0.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;



extern "C" {
void fn_1_297214(void *arg0, void *arg1);

void fn_1_297214(void *arg0, void *arg1) {
    *(f32*)((char*)(arg0)  + 0x40) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x44) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x20) = (f32) *(f32*)((char*)(arg1)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x24) = (f32) *(f32*)((char*)(arg1)  + 0x14);
    *(f32*)((char*)(arg0)  + 0x28) = (f32) *(f32*)((char*)(arg1)  + 0x18);
    *(f32*)((char*)(arg0)  + 0x30) = (f32) *(f32*)((char*)(arg1)  + 0x20);
    *(f32*)((char*)(arg0)  + 0x34) = (f32) *(f32*)((char*)(arg1)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x38) = (f32) *(f32*)((char*)(arg1)  + 0x28);
}

}
