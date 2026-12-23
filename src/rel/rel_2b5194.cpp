// REL unit .text 0x2B5194..0x2B51C0 (carved from auto/tu_2b5194):
// fills a 6-float record with five 1.0 and one 0.5.
typedef float f32;

extern "C" {
extern f32 lbl_1_rodata_1C3C8;
extern f32 lbl_1_rodata_1C3CC;
void fn_1_2B5194(f32 *p);
}

void fn_1_2B5194(f32 *p) {
    f32 v[6];
    v[0] = lbl_1_rodata_1C3C8; v[1] = lbl_1_rodata_1C3C8; v[2] = lbl_1_rodata_1C3C8;
    v[3] = lbl_1_rodata_1C3C8; v[4] = lbl_1_rodata_1C3C8; v[5] = lbl_1_rodata_1C3CC;
    p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; p[3] = v[3]; p[4] = v[4]; p[5] = v[5];
}
