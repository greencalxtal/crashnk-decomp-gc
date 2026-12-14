// REL unit .text 0x2B75A0..0x2B760C (carved from auto/tu_2b75a0):
// initialises a parameter record; mode 1 and mode 0 override the defaults.
typedef float f32;
typedef signed int s32;

struct Rec75A0 {
    f32 f0;    // 0x00
    s32 f4;    // 0x04
    s32 f8;    // 0x08
    s32 fC;    // 0x0C
    s32 f10;   // 0x10
};

extern "C" {
extern f32 lbl_1_rodata_1C438;
extern f32 lbl_1_rodata_1C43C;
extern f32 lbl_1_rodata_1C440;
void fn_1_2B75A0(Rec75A0 *r, s32 mode);
}

void fn_1_2B75A0(Rec75A0 *r, s32 mode) {
    r->fC = r->f10 = 5;
    r->f0 = lbl_1_rodata_1C438;
    r->f4 = 0x3E8;
    r->f8 = 10;
    switch (mode) {
    case 1:
        r->f0 = lbl_1_rodata_1C43C;
        r->f8 = 0x1E;
        break;
    case 0:
        r->f0 = lbl_1_rodata_1C440;
        break;
    }
}
