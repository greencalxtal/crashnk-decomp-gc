// REL unit .text 0x1B1AC4..0x1B21D0:
//   fn_1_1B1AC4(arg0, arg1): vtable slot 27 (+0x6C) call on
//     fn_1_136A10(*(*lbl_1_bss_730+0x54), 1); fn_1_1D4598(arg0, arg1);
//     arena at lbl_1_bss_4CBF8 filled from slot 7 (+0x1C) alloc of
//     0x1040 bytes (base +0x4FC, recs = base+0x1000 at +0x500, used/
//     count zeroed); mode switch on *(lbl_1_bss_28B0+0x60) calls
//     fn_1_1CD178 on the 24ED0 table entries (10: +0xBC, 2: +0xD4,
//     6: +0xE8); arena byte +0x4F9 = 1, fn_1_136A10 again,
//     fn_1_1B1C04 on its result, byte = 0. Returns 1.
//   fn_1_1B1C04(arg0): if lbl_1_bss_502AC is null, allocates 0x38C
//     through arg0 vtable slot 7 and constructs it with
//     fn_1_1B1C78(alloc, arg0); stores and returns lbl_1_bss_502AC.
//   fn_1_1B1C78(a, pool): a+0 = pool; calls the 45 ref-array twin
//     functions at descending +0x374..+4 offsets with the words of
//     lbl_1_data_26880; installs lbl_1_data_251E8 addresses at the
//     +0x14-stride slots (+0x388 = base). Returns a.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_24ED0[];
extern char lbl_1_data_251E8[];
extern void* lbl_1_data_26880[];
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern u8 lbl_1_bss_4CBF8[];
extern void* lbl_1_bss_502AC;
void* fn_1_136A10(void* a, int b);
void fn_1_1D4598(s32 a, s32 b);
void fn_1_1CD178(char* a);
char* fn_1_1B1C04(void* a);
char* fn_1_1B1C78(char* a, void* pool);
void fn_1_1B228C(char* a, void* b);
void fn_1_1B24D4(char* a, void* b);
void fn_1_1B271C(char* a, void* b);
void fn_1_1B2964(char* a, void* b);
void fn_1_1B2BAC(char* a, void* b);
void fn_1_1B2DF4(char* a, void* b);
void fn_1_1B303C(char* a, void* b);
void fn_1_1B3284(char* a, void* b);
void fn_1_1B34CC(char* a, void* b);
void fn_1_1B3714(char* a, void* b);
void fn_1_1B395C(char* a, void* b);
void fn_1_1B3BA4(char* a, void* b);
void fn_1_1B3DEC(char* a, void* b);
void fn_1_1B4034(char* a, void* b);
void fn_1_1B427C(char* a, void* b);
void fn_1_1B44C4(char* a, void* b);
void fn_1_1B470C(char* a, void* b);
void fn_1_1B4954(char* a, void* b);
void fn_1_1B4B9C(char* a, void* b);
void fn_1_1B4DE4(char* a, void* b);
void fn_1_1B502C(char* a, void* b);
void fn_1_1B5274(char* a, void* b);
void fn_1_1B54BC(char* a, void* b);
void fn_1_1B5704(char* a, void* b);
void fn_1_1B594C(char* a, void* b);
void fn_1_1B5B94(char* a, void* b);
void fn_1_1B5DDC(char* a, void* b);
void fn_1_1B6024(char* a, void* b);
void fn_1_1B626C(char* a, void* b);
void fn_1_1B64B4(char* a, void* b);
void fn_1_1B66FC(char* a, void* b);
void fn_1_1B6944(char* a, void* b);
void fn_1_1B6B8C(char* a, void* b);
void fn_1_1B6DD4(char* a, void* b);
void fn_1_1B701C(char* a, void* b);
void fn_1_1B7264(char* a, void* b);
void fn_1_1B74AC(char* a, void* b);
void fn_1_1B76F4(char* a, void* b);
void fn_1_1B793C(char* a, void* b);
void fn_1_1B7B84(char* a, void* b);
void fn_1_1B7DCC(char* a, void* b);
void fn_1_1B8014(char* a, void* b);
void fn_1_1B825C(char* a, void* b);
void fn_1_1B84A4(char* a, void* b);
void fn_1_1B86EC(char* a, void* b);
}

extern "C" char* fn_1_1B1C78(char* a, void* pool) {
    char* tbl251E8 = lbl_1_data_251E8;
    void** tbl26880 = lbl_1_data_26880;
    *(void**)a = pool;
    fn_1_1B86EC(a + 4, tbl26880[0]);
    fn_1_1B84A4(a + 0x18, tbl26880[1]);
    fn_1_1B825C(a + 0x2C, tbl26880[2]);
    fn_1_1B8014(a + 0x40, tbl26880[3]);
    fn_1_1B7DCC(a + 0x54, tbl26880[4]);
    fn_1_1B7B84(a + 0x68, tbl26880[5]);
    fn_1_1B793C(a + 0x7C, tbl26880[6]);
    fn_1_1B76F4(a + 0x90, tbl26880[7]);
    fn_1_1B74AC(a + 0xA4, tbl26880[8]);
    fn_1_1B7264(a + 0xB8, tbl26880[9]);
    fn_1_1B701C(a + 0xCC, tbl26880[10]);
    fn_1_1B6DD4(a + 0xE0, tbl26880[11]);
    fn_1_1B6B8C(a + 0xF4, tbl26880[12]);
    fn_1_1B6944(a + 0x108, tbl26880[13]);
    fn_1_1B66FC(a + 0x11C, tbl26880[14]);
    fn_1_1B64B4(a + 0x130, tbl26880[15]);
    fn_1_1B626C(a + 0x144, tbl26880[16]);
    fn_1_1B6024(a + 0x158, tbl26880[17]);
    fn_1_1B5DDC(a + 0x16C, tbl26880[18]);
    fn_1_1B5B94(a + 0x180, tbl26880[19]);
    fn_1_1B594C(a + 0x194, tbl26880[20]);
    fn_1_1B5704(a + 0x1A8, tbl26880[21]);
    fn_1_1B54BC(a + 0x1BC, tbl26880[22]);
    fn_1_1B5274(a + 0x1D0, tbl26880[23]);
    fn_1_1B502C(a + 0x1E4, tbl26880[24]);
    fn_1_1B4DE4(a + 0x1F8, tbl26880[25]);
    fn_1_1B4B9C(a + 0x20C, tbl26880[26]);
    fn_1_1B4954(a + 0x220, tbl26880[27]);
    fn_1_1B470C(a + 0x234, tbl26880[28]);
    fn_1_1B44C4(a + 0x248, tbl26880[29]);
    fn_1_1B427C(a + 0x25C, tbl26880[30]);
    fn_1_1B4034(a + 0x270, tbl26880[31]);
    fn_1_1B3DEC(a + 0x284, tbl26880[32]);
    fn_1_1B3BA4(a + 0x298, tbl26880[33]);
    fn_1_1B395C(a + 0x2AC, tbl26880[34]);
    fn_1_1B3714(a + 0x2C0, tbl26880[35]);
    fn_1_1B34CC(a + 0x2D4, tbl26880[36]);
    fn_1_1B3284(a + 0x2E8, tbl26880[37]);
    fn_1_1B303C(a + 0x2FC, tbl26880[38]);
    fn_1_1B2DF4(a + 0x310, tbl26880[39]);
    fn_1_1B2BAC(a + 0x324, tbl26880[40]);
    fn_1_1B2964(a + 0x338, tbl26880[41]);
    fn_1_1B271C(a + 0x34C, tbl26880[42]);
    fn_1_1B24D4(a + 0x360, tbl26880[43]);
    fn_1_1B228C(a + 0x374, tbl26880[44]);
    *(void**)(a + 0x388) = tbl251E8;
    *(void**)(a + 0x14) = tbl251E8 + 8;
    *(void**)(a + 0x28) = tbl251E8 + 0x14;
    *(void**)(a + 0x3C) = tbl251E8 + 0x20;
    *(void**)(a + 0x50) = tbl251E8 + 0x2C;
    *(void**)(a + 0x64) = tbl251E8 + 0x38;
    *(void**)(a + 0x78) = tbl251E8 + 0x44;
    *(void**)(a + 0x8C) = tbl251E8 + 0x50;
    *(void**)(a + 0xA0) = tbl251E8 + 0x5C;
    *(void**)(a + 0xB4) = tbl251E8 + 0x68;
    *(void**)(a + 0xC8) = tbl251E8 + 0x74;
    *(void**)(a + 0xDC) = tbl251E8 + 0x80;
    *(void**)(a + 0xF0) = tbl251E8 + 0x8C;
    *(void**)(a + 0x104) = tbl251E8 + 0x98;
    *(void**)(a + 0x118) = tbl251E8 + 0xA4;
    *(void**)(a + 0x12C) = tbl251E8 + 0xB0;
    *(void**)(a + 0x140) = tbl251E8 + 0xBC;
    *(void**)(a + 0x154) = tbl251E8 + 0xC8;
    *(void**)(a + 0x168) = tbl251E8 + 0xD4;
    *(void**)(a + 0x17C) = tbl251E8 + 0xE0;
    *(void**)(a + 0x190) = tbl251E8 + 0xEC;
    *(void**)(a + 0x1A4) = tbl251E8 + 0xF8;
    *(void**)(a + 0x1B8) = tbl251E8 + 0x104;
    *(void**)(a + 0x1CC) = tbl251E8 + 0x110;
    *(void**)(a + 0x1E0) = tbl251E8 + 0x11C;
    *(void**)(a + 0x1F4) = tbl251E8 + 0x128;
    *(void**)(a + 0x208) = tbl251E8 + 0x134;
    *(void**)(a + 0x21C) = tbl251E8 + 0x140;
    *(void**)(a + 0x230) = tbl251E8 + 0x14C;
    *(void**)(a + 0x244) = tbl251E8 + 0x158;
    *(void**)(a + 0x258) = tbl251E8 + 0x164;
    *(void**)(a + 0x26C) = tbl251E8 + 0x170;
    *(void**)(a + 0x280) = tbl251E8 + 0x17C;
    *(void**)(a + 0x294) = tbl251E8 + 0x188;
    *(void**)(a + 0x2A8) = tbl251E8 + 0x194;
    *(void**)(a + 0x2BC) = tbl251E8 + 0x1A0;
    *(void**)(a + 0x2D0) = tbl251E8 + 0x1AC;
    *(void**)(a + 0x2E4) = tbl251E8 + 0x1B8;
    *(void**)(a + 0x2F8) = tbl251E8 + 0x1C4;
    *(void**)(a + 0x30C) = tbl251E8 + 0x1D0;
    *(void**)(a + 0x320) = tbl251E8 + 0x1DC;
    *(void**)(a + 0x334) = tbl251E8 + 0x1E8;
    *(void**)(a + 0x348) = tbl251E8 + 0x1F4;
    *(void**)(a + 0x35C) = tbl251E8 + 0x200;
    *(void**)(a + 0x370) = tbl251E8 + 0x20C;
    *(void**)(a + 0x384) = tbl251E8 + 0x218;
    return a;
}

extern "C" char* fn_1_1B1C04(void* arg0) {
    if (lbl_1_bss_502AC == 0) {
        void** vt = *(void***)arg0;
        char* obj = ((char* (*)(void*, s32))vt[7])(arg0, 0x38C);
        if (obj != 0) {
            obj = fn_1_1B1C78(obj, arg0);
        }
        lbl_1_bss_502AC = obj;
    }
    return (char*)lbl_1_bss_502AC;
}

extern "C" s32 fn_1_1B1AC4(s32 arg0, s32 arg1) {
    void* ctx = *(void**)((char*)lbl_1_bss_730 + 0x54);
    void* pool = fn_1_136A10(ctx, 1);
    void** vt = *(void***)pool;
    ((void (*)(void*))vt[0x6C / 4])(pool);
    fn_1_1D4598(arg0, arg1);
    void* pool2 = fn_1_136A10(ctx, 1);
    void** vt2 = *(void***)pool2;
    char* base = ((char* (*)(void*, s32))vt2[7])(pool2, 0x1040);
    *(char**)(lbl_1_bss_4CBF8 + 0x4FC) = base;
    *(char**)(lbl_1_bss_4CBF8 + 0x500) = base + 0x1000;
    *(s32*)(lbl_1_bss_4CBF8 + 0x504) = 0;
    *(s32*)(lbl_1_bss_4CBF8 + 0x508) = 0;
    switch (*(s32*)((char*)lbl_1_bss_28B0 + 0x60)) {
    case 10:
        fn_1_1CD178(lbl_1_data_24ED0 + 0xBC);
        break;
    case 2:
        fn_1_1CD178(lbl_1_data_24ED0 + 0xD4);
        break;
    case 6:
        fn_1_1CD178(lbl_1_data_24ED0 + 0xE8);
        break;
    }
    lbl_1_bss_4CBF8[0x4F9] = 1;
    void* pool3 = fn_1_136A10(ctx, 1);
    fn_1_1B1C04(pool3);
    lbl_1_bss_4CBF8[0x4F9] = 0;
    return 1;
}
