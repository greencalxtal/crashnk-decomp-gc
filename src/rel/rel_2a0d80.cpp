// REL unit .text 0x2A0D80..0x2A0E90 (carved from auto/tu_2a0d80):
// fn_1_2A0D80/fn_1_2A0E08 grow the arg0 buffer (count at +0x0,
// pointer at +8): allocate double capacity via fn_1_236D64, copy
// via fn_1_2396A0, free the old buffer via fn_1_236F64(ptr,size,4).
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
void fn_1_2A0D80(void *arg0);
void fn_1_2A0E08(void *arg0);
void* fn_1_236D64(u32 arg0, int align);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_2396A0(void* dst, void* src, s32 size);

void fn_1_2A0D80(void *arg0) {
    s32 temp_r0;
    void *temp_r31;
    s32 var_r30;

    var_r30 = 2;
    temp_r0 = *(u32*)((char*)(arg0)  + 0x0);
    if (temp_r0 != 0) {
        var_r30 = temp_r0 * 2;
    }
    temp_r31 = fn_1_236D64(var_r30 * 4, 4);
    fn_1_2396A0(temp_r31, *(void **)((char *)arg0 + 0x8), *(u32 *)((char *)arg0 + 0x0) * 4);
    fn_1_236F64(*(void **)((char *)arg0 + 0x8), *(u32 *)((char *)arg0 + 0x0) * 4, 4);
    *(u32*)((char*)(arg0)  + 0x0) = var_r30;
    *(void **)((char *)arg0 + 0x8) = temp_r31;
}
void fn_1_2A0E08(void *arg0) {
    s32 temp_r0;
    void *temp_r31;
    s32 var_r30;

    var_r30 = 2;
    temp_r0 = *(u32*)((char*)(arg0)  + 0x0);
    if (temp_r0 != 0) {
        var_r30 = temp_r0 * 2;
    }
    temp_r31 = fn_1_236D64(var_r30 * 4, 4);
    fn_1_2396A0(temp_r31, *(void **)((char *)arg0 + 0x8), *(u32 *)((char *)arg0 + 0x0) * 4);
    fn_1_236F64(*(void **)((char *)arg0 + 0x8), *(u32 *)((char *)arg0 + 0x0) * 4, 4);
    *(u32*)((char*)(arg0)  + 0x0) = var_r30;
    *(void **)((char *)arg0 + 0x8) = temp_r31;
}

}
