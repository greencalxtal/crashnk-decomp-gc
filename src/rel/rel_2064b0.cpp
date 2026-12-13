// REL unit .text 0x2064B0..0x206530: flag-word setters at +0x100 and the
// squared-float store to lbl_1_data_2DBD8. Verified against the retail
// disassembly (fn_1_2064DC is the inverted bit-1 form).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Arg64B0 {
    u8 pad000[0x100];
    u32 f100;   // +0x100
};

extern "C" {
extern f32 lbl_1_data_2DBD8[];
}

extern "C" s32 fn_1_2064B0(Arg64B0* arg0, u8 arg1) {
    if (arg1 != 0)
        arg0->f100 = arg0->f100 | 1;
    else
        arg0->f100 = arg0->f100 & 0xFFFFFFFEu;
    return 1;
}

extern "C" s32 fn_1_2064DC(Arg64B0* arg0, u8 arg1) {
    if (arg1 != 0)
        arg0->f100 = arg0->f100 & 0xFFFFFFFDu;
    else
        arg0->f100 = arg0->f100 | 2;
    return 1;
}

extern "C" s32 fn_1_206508(f32 farg0, f32 farg1, f32 farg2) {
    lbl_1_data_2DBD8[0] = farg2 * farg2;
    lbl_1_data_2DBD8[1] = farg1 * farg1;
    lbl_1_data_2DBD8[2] = farg0 * farg0;
    return 1;
}
