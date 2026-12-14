// REL unit .text 0x2A028C..0x2A0334 (carved from auto/tu_2a028c):
// fn_1_2A028C copies four vec3s into the arg0 matrix rows;
// fn_1_2A02F0 writes the identity matrix.  EQUIVALENT, not
// matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;



extern "C" {
void fn_1_2A028C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
void fn_1_2A02F0(void *arg0);

void fn_1_2A028C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    *(f32*)((char*)(arg0)  + 0x0) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x8) = (f32) *(f32*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x10) = (f32) *(f32*)((char*)(arg2)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) *(f32*)((char*)(arg2)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x18) = (f32) *(f32*)((char*)(arg2)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x20) = (f32) *(f32*)((char*)(arg3)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x24) = (f32) *(f32*)((char*)(arg3)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x28) = (f32) *(f32*)((char*)(arg3)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x30) = (f32) *(f32*)((char*)(arg4)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x34) = (f32) *(f32*)((char*)(arg4)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x38) = (f32) *(f32*)((char*)(arg4)  + 0x8);
}
void fn_1_2A02F0(void *arg0) {
    *(f32*)((char*)(arg0)  + 0x0) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x4) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x8) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x10) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x14) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x18) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x20) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x24) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x28) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x30) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x34) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x38) = 0.0f;
}

}
