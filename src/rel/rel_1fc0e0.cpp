// REL unit .text 0x1FC0E0..0x1FC61C: meta field registration of vvHHSprites.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

struct HHField {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25;
    u8 f26;
    u8 pad27[0x34 - 0x27];
    u8 f34;
    u8 pad35[3];
    u32 f38;
};

extern "C" {
void fn_80045A94(void* f, int a);
void fn_8003A1D4(void* f, float v);
void fn_8001F2FC(void* f, int a);
void fn_80056B24(void* fn);
void fn_1_1FC63C();
extern char lbl_1_data_2C8A0[];
extern float lbl_1_rodata_174F0;
extern FRt* lbl_1_bss_5A928[];
extern u32 lbl_1_bss_5A9D0;
extern u32 lbl_1_bss_5A994;
extern u32 lbl_80239760;
extern u32 lbl_80239548;
extern u32 lbl_80239418;
extern u32 lbl_80239350;
extern u32 lbl_80239300;
extern u32 lbl_80239390;
extern u32 lbl_80239438;
}

static inline HHField* hhField(FRt* m, s32 idx) {
    return (HHField*)fn_80056674(m, idx);
}

#define HH_META_FIELD(n, var)                                      \
    f = hhField(m, idx + n);                                       \
    if (var == 0) var = fn_800575B0(lbl_802329D0->f34);            \
    f->f38 = var;                                                  \
    f->f34 = 1;                                                    \
    f->f26 = 0;

#pragma opt_propagation off
extern "C" void fn_1_1FC0E0() {
    char* str = lbl_1_data_2C8A0;
    FRt* m = lbl_1_bss_5A928[0];
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x34, 0x1A);
    fn_80045A94(hhField(m, idx), -1);
    fn_8003A1D4(hhField(m, idx + 1), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 2), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 3), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 4), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 5), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 6), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 7), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 8), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 9), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 10), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 11), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 12), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 13), lbl_1_rodata_174F0);
    fn_8003A1D4(hhField(m, idx + 14), lbl_1_rodata_174F0);
    HHField* f = hhField(m, idx + 0xF);
    f->f24 = 3;
    f->f26 = 0;
    HH_META_FIELD(0x10, lbl_1_bss_5A9D0)
    HH_META_FIELD(0x11, lbl_1_bss_5A994)
    HH_META_FIELD(0x12, lbl_80239760)
    HH_META_FIELD(0x13, lbl_80239548)
    HH_META_FIELD(0x14, lbl_80239418)
    HH_META_FIELD(0x15, lbl_80239350)
    HH_META_FIELD(0x16, lbl_80239300)
    HH_META_FIELD(0x17, lbl_80239390)
    HH_META_FIELD(0x18, lbl_80239438)
    f = hhField(m, idx + 0x19);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    fn_80056738(m, str + 0x264, str + 0x2CC, str + 0x334, idx);
    fn_80056B24((void*)fn_1_1FC63C);
}
