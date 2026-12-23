// REL unit .text 0x29D234..0x29D268 (carved from auto/tu_29d234):
// fn_1_29D234 zeroes the +0/+0x4/+0x8 words (byte at +1), sets
// +0xC to 1.0f and +0x18 to 0.0f.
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
void fn_1_29D234(void *arg0);

void fn_1_29D234(void *arg0) {
    *(u32*)((char*)(arg0)  + 0x0) = 0;
    *(u8*)((char*)(arg0)  + 0x1) = 0;
    *(f32*)((char*)(arg0)  + 0x4) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x8) = 0.0f;
    *(f32*)((char*)(arg0)  + 0xc) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x18) = 0.0f;
}

}
