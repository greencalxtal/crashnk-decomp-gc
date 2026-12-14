// REL unit .text 0x2A5064..0x2A50AC (carved from auto/tu_2a5064):
// fn_1_2A5064 base-ctor: fn_1_2349E8(arg0), vtable stamp
// &lbl_1_data_37D84 at +0, lbl_1_bss_67004 float at +0x14.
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
extern char lbl_1_data_37D84;
extern f32 lbl_1_bss_67004;
void *fn_1_2A5064(void *arg0);
void fn_1_2349E8(char *self);

void *fn_1_2A5064(void *arg0) {
    fn_1_2349E8((char *)arg0);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_37D84;
    *(f32 *)((char *)arg0 + 0x14) = lbl_1_bss_67004;
    return arg0;
}

}
