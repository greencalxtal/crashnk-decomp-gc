// REL unit .text 0x20696C..0x206B80: meta field registration of
// vvWeldSparks.
#include "rel/vv_weld.h"

extern "C" {
void fn_8003A1D4(void* f, float v);
void fn_8006D7D4();
void fn_80045A94(void* f, int a);
extern u32 lbl_80233B44;
extern u32 lbl_1_bss_59E04;
extern float lbl_1_rodata_17658;
extern void* lbl_1_bss_5C1C0[];
extern char lbl_1_data_2DD38[];
extern float lbl_1_rodata_1765C;
extern float lbl_1_rodata_17660;
}

struct WeldField {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[0x26 - 0x16];
    u8 f26;
    u8 pad27;
    u8 f28;
    u8 pad29[0x38 - 0x29];
    u32 f38;
    u32 f3c;    // written as a byte after f38
};

static inline void* meta(void** p) { return *p; }
static inline WeldField* field(void* m, s32 idx) { return (WeldField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_20696C() {
    void* m = meta(lbl_1_bss_5C1C0);
    char* str = lbl_1_data_2DD38;
    s32 base = fn_80056B18(m);
    WeldField* f;
    fn_800566BC(m, str + 0x18, 0x11);
    f = field(m, base + 1);
    f->f38 = sceneTexType(&lbl_1_bss_59E04);
    *(u8*)&f->f3c = 0;
    f = field(m, base + 2);
    f->f14 = 8;
    f->f26 = 0;
    f = field(m, base + 3);
    f->f14 = 8;
    f->f26 = 0;
    field(m, base + 5)->f14 = 0x48;
    f = field(m, base + 6);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    f->f3c = lbl_80233B44;
    fn_80045A94(field(m, base + 7), -1);
    f = field(m, base + 9);
    f->f14 = 4;
    f->f26 = 0;
    f->f28 = 4;
    f = field(m, base + 0xB);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    f->f3c = lbl_80233B44;
    fn_8003A1D4(field(m, base + 0xC), lbl_1_rodata_17658);
    f = field(m, base + 0xF);
    fn_8003A1D4(f, lbl_1_rodata_1765C);
    f->f26 = 0;
    f = field(m, base + 0x10);
    fn_8003A1D4(f, lbl_1_rodata_17660);
    f->f26 = 0;
    fn_80056738(m, str + 0x11C, str + 0x160, str + 0x1A4, base);
}
