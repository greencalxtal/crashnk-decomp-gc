// REL unit .text 0x2ABEC8..0x2ABF60 (carved from auto/tu_2abec8):
// ctor fn_1_2ABEC8 (fn_1_2349E8 base, stamp, version-warning
// via fn_1_23939C + lbl_1_data_34090 callback, ceil field).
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
extern void *lbl_1_data_34090;
extern char lbl_1_data_381BC;
extern char lbl_1_rodata_1C18C;
extern f32 lbl_1_rodata_1C188;
extern char lbl_1_rodata_1C1D8;
extern char lbl_1_rodata_1C1E0;
extern f32 lbl_1_rodata_1C1F0;
void *fn_1_2ABEC8(void *arg0, u32 arg1);
void fn_1_2349E8(char *self);
int fn_1_23939C(char *buffer, const char *format, ...);
double ceil(double x);

void *fn_1_2ABEC8(void *arg0, u32 arg1) {
    char sp8[0x100];
    f32 temp_f2;

    fn_1_2349E8((char *)arg0);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_381BC;
    *(u32 *)((char *)arg0 + 0x14) = 0;
    *(u32 *)((char *)arg0 + 0x18) = 0;
    *(u32 *)((char *)arg0 + 0x1C) = 0;
    *(u32 *)((char *)arg0 + 0x20) = 0;
    *(f32 *)((char *)arg0 + 0x24) = lbl_1_rodata_1C188;
    if (arg1 != 0U) {
        fn_1_23939C(sp8, &lbl_1_rodata_1C18C, 0, arg1);
        ((void (*)(const char *, char *, const char *, s32))lbl_1_data_34090)(&lbl_1_rodata_1C1D8, sp8,
                                                                                &lbl_1_rodata_1C1E0, 0x23);
    }
    temp_f2 = (f32)ceil(*(f64 *)&lbl_1_rodata_1C1F0);
    *(u32 *)((char *)arg0 + 0x20) = (s32)temp_f2;
    *(f32 *)((char *)arg0 + 0x24) = lbl_1_rodata_1C188 - temp_f2;
    return arg0;
}

}
