// REL unit .text 0x206F2C..0x2070B8: meta field registration of
// vvWeldSFX.
#include "rel/vv_weld.h"

extern "C" {
void fn_8003A1D4(void* f, float v);
extern u32 lbl_1_bss_5C1C0;
extern u32 lbl_1_bss_5C230;
extern void* lbl_1_bss_5C208[];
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
extern "C" void fn_1_206F2C() {
    void* m = meta(lbl_1_bss_5C208);
    char* str = lbl_1_data_2DD38;
    s32 base = fn_80056B18(m);
    WeldField* f;
    fn_800566BC(m, str + 0x200, 9);
    f = field(m, base + 1);
    f->f38 = sceneTexType(&lbl_1_bss_5C1C0);
    *(u8*)&f->f3c = 0;
    f = field(m, base + 2);
    f->f38 = sceneTexType(&lbl_1_bss_5C230);
    *(u8*)&f->f3c = 0;
    f = field(m, base + 4);
    fn_8003A1D4(f, lbl_1_rodata_1765C);
    f->f26 = 0;
    f = field(m, base + 5);
    fn_8003A1D4(f, lbl_1_rodata_1765C);
    f->f26 = 0;
    f = field(m, base + 8);
    fn_8003A1D4(f, lbl_1_rodata_17660);
    f->f26 = 0;
    fn_80056738(m, str + 0x274, str + 0x298, str + 0x2BC, base);
}
