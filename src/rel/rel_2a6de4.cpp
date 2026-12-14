// REL unit .text 0x2A6DE4..0x2A6E58 (carved from auto/tu_2a6de4):
// static initializer: copies __float_epsilon/max/min into
// lbl_1_bss_67040+0/+4/+8, constructs the +0x18 subobject via
// fn_1_2A6D18, registers fn_1_2A6D80 as its global dtor.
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
extern s32 lbl_1_bss_67040;
extern float __float_epsilon;
extern float __float_max;
extern float __float_min;
void fn_1_2A6DE4(void);
void fn_1_2A6D18(void *arg0);
void *fn_1_2A6D80(void *self, short flags);
void __register_global_object(void *object, void *dtor, void *node);

void fn_1_2A6DE4(void) {
    *(f32 *)((char *)&lbl_1_bss_67040 + 0x0) = __float_epsilon;
    *(f32 *)((char *)&lbl_1_bss_67040 + 0x4) = __float_max;
    *(f32 *)((char *)&lbl_1_bss_67040 + 0x8) = __float_min;
    fn_1_2A6D18((void *)((char *)&lbl_1_bss_67040 + 0x18));
    __register_global_object((void *)((char *)&lbl_1_bss_67040 + 0x18), (void *)fn_1_2A6D80,
                             (void *)((char *)&lbl_1_bss_67040 + 0xC));
}

}
