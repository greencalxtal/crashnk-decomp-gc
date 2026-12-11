// REL unit .text 0x1E7CD8..0x1E7D40 (tail of auto/tu_1e732c): converts two
// unsigned counts to float, stores them at +0x4CC/+0x4C8 of the global float
// block lbl_1_bss_566C8 and their reciprocals, scaled by the rodata constant,
// at +0x4C4/+0x4C0.

extern "C" {
extern float lbl_1_rodata_17388;
extern unsigned char lbl_1_bss_566C8[];

void fn_1_1E7CD8(unsigned int a, unsigned int b) {
    float fa = (float)a;
    float fb = (float)b;
    *(float*)(lbl_1_bss_566C8 + 0x4CC) = fa;
    *(float*)(lbl_1_bss_566C8 + 0x4C8) = fb;
    *(float*)(lbl_1_bss_566C8 + 0x4C4) = lbl_1_rodata_17388 / fa;
    *(float*)(lbl_1_bss_566C8 + 0x4C0) = lbl_1_rodata_17388 / fb;
}
}
