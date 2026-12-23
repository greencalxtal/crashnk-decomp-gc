// REL unit .text 0x2AA8AC..0x2AA8D0 (carved from auto/tu_2aa8ac):
// fn_1_2AA8AC copies the 4 floats at arg1+0..0xC into
// arg0+0x20..0x2C.  EQUIVALENT, not matching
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



extern "C" {
void fn_1_2AA8AC(void *arg0, void *arg1);

void fn_1_2AA8AC(void *arg0, void *arg1) {
    *(f32*)((char*)(arg0)  + 0x20) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x24) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x28) = (f32) *(f32*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x2c) = (f32) *(f32*)((char*)(arg1)  + 0xc);
}

}
