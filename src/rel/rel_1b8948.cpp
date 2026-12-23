// REL unit .text 0x1B8948..0x1B8D58 (fn_1_1B8948): installs the
// lbl_1_data_251E8 table addresses at the +0x14-stride slots of arg0
// (+0x14..+0x384, plus +0x388 = table base), then calls the 45
// ref-array twin initialisers/destructors at +0x374 down to +4 with a
// zero second argument, and frees arg0 when the s16 size argument is
// positive. Returns arg0.
//
// Matching (byte-for-byte).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed short s16;

extern "C" {
extern char lbl_1_data_251E8[];
void fn_80006E00(void* a);
void fn_1_1B21D0(char* a, int b);
void fn_1_1B2418(char* a, int b);
void fn_1_1B2660(char* a, int b);
void fn_1_1B28A8(char* a, int b);
void fn_1_1B2AF0(char* a, int b);
void fn_1_1B2D38(char* a, int b);
void fn_1_1B2F80(char* a, int b);
void fn_1_1B31C8(char* a, int b);
void fn_1_1B3410(char* a, int b);
void fn_1_1B3658(char* a, int b);
void fn_1_1B38A0(char* a, int b);
void fn_1_1B3AE8(char* a, int b);
void fn_1_1B3D30(char* a, int b);
void fn_1_1B3F78(char* a, int b);
void fn_1_1B41C0(char* a, int b);
void fn_1_1B4408(char* a, int b);
void fn_1_1B4650(char* a, int b);
void fn_1_1B4898(char* a, int b);
void fn_1_1B4AE0(char* a, int b);
void fn_1_1B4D28(char* a, int b);
void fn_1_1B4F70(char* a, int b);
void fn_1_1B51B8(char* a, int b);
void fn_1_1B5400(char* a, int b);
void fn_1_1B5648(char* a, int b);
void fn_1_1B5890(char* a, int b);
void fn_1_1B5AD8(char* a, int b);
void fn_1_1B5D20(char* a, int b);
void fn_1_1B5F68(char* a, int b);
void fn_1_1B61B0(char* a, int b);
void fn_1_1B63F8(char* a, int b);
void fn_1_1B6640(char* a, int b);
void fn_1_1B6888(char* a, int b);
void fn_1_1B6AD0(char* a, int b);
void fn_1_1B6D18(char* a, int b);
void fn_1_1B6F60(char* a, int b);
void fn_1_1B71A8(char* a, int b);
void fn_1_1B73F0(char* a, int b);
void fn_1_1B7638(char* a, int b);
void fn_1_1B7880(char* a, int b);
void fn_1_1B7AC8(char* a, int b);
void fn_1_1B7D10(char* a, int b);
void fn_1_1B7F58(char* a, int b);
void fn_1_1B81A0(char* a, int b);
void fn_1_1B83E8(char* a, int b);
void fn_1_1B8630(char* a, int b);

}

extern "C" char* fn_1_1B8948(char* a, s16 arg1) {
    if (a != 0) {
        char* tbl = lbl_1_data_251E8;
    *(void**)(a + 0x388) = tbl;
    *(void**)(a + 0x14) = tbl + 8;
    *(void**)(a + 0x28) = tbl + 0x14;
    *(void**)(a + 0x3C) = tbl + 0x20;
    *(void**)(a + 0x50) = tbl + 0x2C;
    *(void**)(a + 0x64) = tbl + 0x38;
    *(void**)(a + 0x78) = tbl + 0x44;
    *(void**)(a + 0x8C) = tbl + 0x50;
    *(void**)(a + 0xA0) = tbl + 0x5C;
    *(void**)(a + 0xB4) = tbl + 0x68;
    *(void**)(a + 0xC8) = tbl + 0x74;
    *(void**)(a + 0xDC) = tbl + 0x80;
    *(void**)(a + 0xF0) = tbl + 0x8C;
    *(void**)(a + 0x104) = tbl + 0x98;
    *(void**)(a + 0x118) = tbl + 0xA4;
    *(void**)(a + 0x12C) = tbl + 0xB0;
    *(void**)(a + 0x140) = tbl + 0xBC;
    *(void**)(a + 0x154) = tbl + 0xC8;
    *(void**)(a + 0x168) = tbl + 0xD4;
    *(void**)(a + 0x17C) = tbl + 0xE0;
    *(void**)(a + 0x190) = tbl + 0xEC;
    *(void**)(a + 0x1A4) = tbl + 0xF8;
    *(void**)(a + 0x1B8) = tbl + 0x104;
    *(void**)(a + 0x1CC) = tbl + 0x110;
    *(void**)(a + 0x1E0) = tbl + 0x11C;
    *(void**)(a + 0x1F4) = tbl + 0x128;
    *(void**)(a + 0x208) = tbl + 0x134;
    *(void**)(a + 0x21C) = tbl + 0x140;
    *(void**)(a + 0x230) = tbl + 0x14C;
    *(void**)(a + 0x244) = tbl + 0x158;
    *(void**)(a + 0x258) = tbl + 0x164;
    *(void**)(a + 0x26C) = tbl + 0x170;
    *(void**)(a + 0x280) = tbl + 0x17C;
    *(void**)(a + 0x294) = tbl + 0x188;
    *(void**)(a + 0x2A8) = tbl + 0x194;
    *(void**)(a + 0x2BC) = tbl + 0x1A0;
    *(void**)(a + 0x2D0) = tbl + 0x1AC;
    *(void**)(a + 0x2E4) = tbl + 0x1B8;
    *(void**)(a + 0x2F8) = tbl + 0x1C4;
    *(void**)(a + 0x30C) = tbl + 0x1D0;
    *(void**)(a + 0x320) = tbl + 0x1DC;
    *(void**)(a + 0x334) = tbl + 0x1E8;
    *(void**)(a + 0x348) = tbl + 0x1F4;
    *(void**)(a + 0x35C) = tbl + 0x200;
    *(void**)(a + 0x370) = tbl + 0x20C;
    *(void**)(a + 0x384) = tbl + 0x218;
    fn_1_1B21D0(a + 0x374, 0);
    fn_1_1B2418(a + 0x360, 0);
    fn_1_1B2660(a + 0x34C, 0);
    fn_1_1B28A8(a + 0x338, 0);
    fn_1_1B2AF0(a + 0x324, 0);
    fn_1_1B2D38(a + 0x310, 0);
    fn_1_1B2F80(a + 0x2FC, 0);
    fn_1_1B31C8(a + 0x2E8, 0);
    fn_1_1B3410(a + 0x2D4, 0);
    fn_1_1B3658(a + 0x2C0, 0);
    fn_1_1B38A0(a + 0x2AC, 0);
    fn_1_1B3AE8(a + 0x298, 0);
    fn_1_1B3D30(a + 0x284, 0);
    fn_1_1B3F78(a + 0x270, 0);
    fn_1_1B41C0(a + 0x25C, 0);
    fn_1_1B4408(a + 0x248, 0);
    fn_1_1B4650(a + 0x234, 0);
    fn_1_1B4898(a + 0x220, 0);
    fn_1_1B4AE0(a + 0x20C, 0);
    fn_1_1B4D28(a + 0x1F8, 0);
    fn_1_1B4F70(a + 0x1E4, 0);
    fn_1_1B51B8(a + 0x1D0, 0);
    fn_1_1B5400(a + 0x1BC, 0);
    fn_1_1B5648(a + 0x1A8, 0);
    fn_1_1B5890(a + 0x194, 0);
    fn_1_1B5AD8(a + 0x180, 0);
    fn_1_1B5D20(a + 0x16C, 0);
    fn_1_1B5F68(a + 0x158, 0);
    fn_1_1B61B0(a + 0x144, 0);
    fn_1_1B63F8(a + 0x130, 0);
    fn_1_1B6640(a + 0x11C, 0);
    fn_1_1B6888(a + 0x108, 0);
    fn_1_1B6AD0(a + 0xF4, 0);
    fn_1_1B6D18(a + 0xE0, 0);
    fn_1_1B6F60(a + 0xCC, 0);
    fn_1_1B71A8(a + 0xB8, 0);
    fn_1_1B73F0(a + 0xA4, 0);
    fn_1_1B7638(a + 0x90, 0);
    fn_1_1B7880(a + 0x7C, 0);
    fn_1_1B7AC8(a + 0x68, 0);
    fn_1_1B7D10(a + 0x54, 0);
    fn_1_1B7F58(a + 0x40, 0);
    fn_1_1B81A0(a + 0x2C, 0);
    fn_1_1B83E8(a + 0x18, 0);
    fn_1_1B8630(a + 4, 0);
        if (arg1 > 0) {
            fn_80006E00(a);
        }
    }
    return a;
}
