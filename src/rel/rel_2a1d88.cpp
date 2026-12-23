// REL unit .text 0x2A1D88..0x2A1DA8 (carved from auto/tu_2a1d88):
// fn_1_2A1D88 zeroes arg0+0/+4, stores *arg1 byte at +8 and
// arg0+4 self-pointer at +0xC.  EQUIVALENT, not matching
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
void fn_1_2A1D88(void *arg0, u8 *arg1);

void fn_1_2A1D88(void *arg0, u8 *arg1) {
    *(u32*)((char*)(arg0)  + 0x0) = 0;
    *(u32*)((char*)(arg0)  + 0x4) = 0;
    *(u8*)((char*)(arg0)  + 0x8) = (u8) *arg1;
    *(void **)((char *)arg0 + 0xC) = (void *)((char *)arg0 + 4);
}

}
