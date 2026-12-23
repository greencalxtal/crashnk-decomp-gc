// REL unit .text 0x1F2FE8..0x1F3164: meta field registration of
// vvParticleArray. Names are local placeholders.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
void fn_8003A1D4(FField* f, float v);
void fn_8001F2FC(FField* f, int a);
void fn_80071C74();
void fn_8003A334();
extern char lbl_1_data_2B810[];
extern float lbl_1_rodata_17470;
extern float lbl_1_rodata_17474;
extern u32 lbl_1_bss_599B8;
extern u32 lbl_80233D34;
extern u32 lbl_80232FE4;
}

struct PField {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[0x26 - 0x16];
    u8 f26;
    u8 pad27[0x3C - 0x27];
    u32 f3C;
};
#define PF(x) ((PField*)fn_80056674(m, x))

static inline FRt* loadMeta(u32* slot) { return (FRt*)*slot; }

#pragma opt_propagation off
extern "C" void fn_1_X001F2FE8() {
    char* str = lbl_1_data_2B810;
    FRt* m = loadMeta(&lbl_1_bss_599B8);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x20, 10);
    PField* f = PF(idx + 1);
    if (lbl_80233D34 == 0) fn_80071C74();
    f->f3C = lbl_80233D34;
    f = PF(idx + 2);
    if (lbl_80232FE4 == 0) fn_8003A334();
    f->f3C = lbl_80232FE4;
    fn_8003A1D4((FField*)fn_80056674(m, idx + 4), lbl_1_rodata_17470);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 5), lbl_1_rodata_17474);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 6), lbl_1_rodata_17470);
    f = PF(idx + 7);
    fn_8003A1D4((FField*)f, lbl_1_rodata_17470);
    f->f26 = 0;
    f = PF(idx + 8);
    f->f14 = 0x80;
    f->f26 = 0;
    fn_8001F2FC((FField*)fn_80056674(m, idx + 9), 1);
    fn_80056738(m, str + 0xD0, str + 0xF8, str + 0x120, idx);
}
