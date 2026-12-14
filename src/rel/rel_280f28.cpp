// REL unit .text 0x280F28..0x280F88: stamp vt chain
// lbl_1_data_3CF0 then lbl_1_data_360AC at +0, floats
// 0.3 at +0x10, 0.4 at +8, 0.1 at +0xC, 0.05 at
// +0x20/+0x24/+0x28 (rodata 1ABD0..1ABDC), arg float
// at +0x2C.

typedef float f32;

extern char lbl_1_data_360AC[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1ABD0;
extern float lbl_1_rodata_1ABD4;
extern float lbl_1_rodata_1ABD8;
extern float lbl_1_rodata_1ABDC;

extern "C" void fn_1_280F28(char* arg0, f32 farg1) {
    *(void**)arg0 = lbl_1_data_3CF0;
    *(void**)arg0 = lbl_1_data_360AC;
    *(f32*)(arg0 + 0x10) = lbl_1_rodata_1ABD0;
    *(f32*)(arg0 + 8) = lbl_1_rodata_1ABD4;
    *(f32*)(arg0 + 0xC) = lbl_1_rodata_1ABD8;
    *(f32*)(arg0 + 0x20) = lbl_1_rodata_1ABDC;
    *(f32*)(arg0 + 0x24) = lbl_1_rodata_1ABDC;
    *(f32*)(arg0 + 0x28) = lbl_1_rodata_1ABDC;
    *(f32*)(arg0 + 0x2C) = farg1;
}
