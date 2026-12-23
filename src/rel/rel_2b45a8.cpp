// REL unit .text 0x2B45A8..0x2B4648 (carved from auto/tu_2b45a8):
// constructor: the parameter record at +4, the 6-float record at +0x18 and a
// set of float fields, ending with the count 4 at +0x50.
typedef float f32;
typedef signed int s32;

extern "C" {
extern f32 lbl_1_rodata_1C3A8;
extern f32 lbl_1_rodata_1C3AC;
extern f32 lbl_1_rodata_1C3B0;
extern f32 lbl_1_rodata_1C3B4;
void fn_1_2B75A0(void *r, s32 mode);
void fn_1_2B5194(f32 *p, s32 mode);
void *fn_1_2B45A8(void *o, s32 mode);
}

void *fn_1_2B45A8(void *o, s32 mode) {
    fn_1_2B75A0((char *)o + 4, mode);
    fn_1_2B5194((f32 *)((char *)o + 0x18), mode);
    *(f32 *)((char *)o + 0x30) = lbl_1_rodata_1C3A8;
    *(f32 *)((char *)o + 0x34) = lbl_1_rodata_1C3AC;
    *(f32 *)((char *)o + 0x38) = lbl_1_rodata_1C3B0;
    *(f32 *)((char *)o + 0x40) = lbl_1_rodata_1C3AC;
    *(f32 *)((char *)o + 0x44) = lbl_1_rodata_1C3AC;
    *(f32 *)((char *)o + 0x48) = lbl_1_rodata_1C3B4;
    *(s32 *)((char *)o + 0x50) = 4;
    return o;
}
