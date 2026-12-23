// REL unit .text 0x20359C..0x20387C: meta field registration of
// vvSmokeGenSimple2.
#include "rel/vv_smoke.h"

extern "C" {
void fn_8006D7D4();
void fn_80045A94(void* f, int a);
void fn_8003A1D4(void* f, float v);
void fn_80071A18(void* f, u32 v);
extern void* lbl_1_bss_5BD9C[];
extern char lbl_1_data_2D780[];
extern u32 lbl_80233B44;
extern u32 lbl_1_bss_59E04;
extern u32 lbl_802396C8;
extern float lbl_1_rodata_17608;
extern float lbl_1_rodata_1760C;
extern float lbl_1_rodata_17610;
}

struct SmokeField {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[0x26 - 0x16];
    u8 f26;
    u8 pad27[0x38 - 0x27];
    u32 f38;
    u32 f3c;    // written as a byte by the field at +5
};

static inline void* meta(void** p) { return *p; }
static inline SmokeField* field(void* m, s32 idx) { return (SmokeField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_20359C() {
    void* m = meta(lbl_1_bss_5BD9C);
    char* str = lbl_1_data_2D780;
    s32 base = fn_80056B18(m);
    SmokeField* f;
    fn_800566BC(m, str + 0x40, 0x16);
    f = field(m, base + 2);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    f->f3c = lbl_80233B44;
    f = field(m, base + 3);
    f->f14 = 4;
    f->f26 = 0;
    fn_80045A94(field(m, base + 4), -1);
    f = field(m, base + 5);
    f->f38 = sceneTexType(&lbl_1_bss_59E04);
    *(u8*)&f->f3c = 0;
    f = field(m, base + 6);
    f->f14 = 8;
    f->f26 = 0;
    f = field(m, base + 7);
    f->f14 = 8;
    f->f26 = 0;
    fn_8003A1D4(field(m, base + 8), lbl_1_rodata_17608);
    f = field(m, base + 0xB);
    fn_8003A1D4(f, lbl_1_rodata_1760C);
    f->f26 = 0;
    f = field(m, base + 0xC);
    fn_8003A1D4(f, lbl_1_rodata_1760C);
    f->f26 = 0;
    field(m, base + 0xD)->f14 = 0xA4;
    f = field(m, base + 0xE);
    fn_8003A1D4(f, lbl_1_rodata_17610);
    f->f26 = 0;
    fn_80045A94(field(m, base + 0xF), 1);
    f = field(m, base + 0x10);
    f->f38 = sceneTexType(&lbl_802396C8);
    fn_80071A18(field(m, base + 0x11), 0xFFFFFF);
    field(m, base + 0x12)->f26 = 0;
    f = field(m, base + 0x13);
    fn_80045A94(f, -1);
    f->f26 = 0;
    f = field(m, base + 0x14);
    fn_80045A94(f, -1);
    f->f26 = 0;
    field(m, base + 0x15)->f26 = 0;
    fn_80056738(m, str + 0x1A0, str + 0x1F8, str + 0x250, base);
}
