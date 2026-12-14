// REL unit .text 0x293394..0x2933EC (carved from auto/tu_293394):
// calls fn_1_28F20C on every s32 element of the array at arg0+0x290
// (count at +0x28C).  EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;



extern "C" {
void fn_1_293394(void *arg0);
s32 fn_1_28F20C(s32);

void fn_1_293394(void *arg0) {
    s32 *p = *(s32 **)((char *)arg0 + 0x290);
    s32 *end = p + *(s32 *)((char *)arg0 + 0x28c);
    for (; p != end; p++) {
        fn_1_28F20C(*p);
    }
}

}
