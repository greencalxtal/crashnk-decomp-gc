// REL unit .text 0x21D354..0x21D5A4: meta field registration (fn_1_21D354).
// fn_80056B18 is called with r4 holding only the high half of
// lbl_1_data_31308 (retail reads an unset register; the callee takes the meta
// object alone).
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

// Field with a cached type object.
struct AField {
    u8 pad0[0x34];
    u8 f34;
    u8 pad35[3];
    u32 f38;
};

extern "C" {
extern FRt* lbl_1_bss_5E520;
extern char lbl_1_data_31308[];
void fn_8003A1D4(FField* f, float v);
void fn_80071A18(FField* f, int a);
void fn_80056B24(void (*fn)());
void fn_1_21D5C4();
extern float lbl_1_rodata_17888;
extern float lbl_1_rodata_1788C;
extern float lbl_1_rodata_17890;
extern u32 lbl_802422E8;
extern u32 lbl_1_bss_5E54C;
extern u32 lbl_1_bss_5E4A8;
extern u32 lbl_802408E0;
}

extern "C" void fn_1_21D354() {
    char* str = lbl_1_data_31308;
    FRt* m = lbl_1_bss_5E520;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x2B0, 10);
    fn_8003A1D4((FField*)fn_80056674(m, idx), lbl_1_rodata_17888);
    fn_80071A18((FField*)fn_80056674(m, idx + 1), 1);
    fn_80071A18((FField*)fn_80056674(m, idx + 2), 1);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 3), lbl_1_rodata_1788C);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 4), lbl_1_rodata_17890);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 5), lbl_1_rodata_17890);
    AField* f = (AField*)fn_80056674(m, idx + 6);
    if (lbl_802422E8 == 0) lbl_802422E8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_802422E8;
    f->f34 = 1;
    f = (AField*)fn_80056674(m, idx + 7);
    if (lbl_1_bss_5E54C == 0) lbl_1_bss_5E54C = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_5E54C;
    f->f34 = 1;
    f = (AField*)fn_80056674(m, idx + 8);
    if (lbl_1_bss_5E4A8 == 0) lbl_1_bss_5E4A8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_5E4A8;
    f->f34 = 1;
    f = (AField*)fn_80056674(m, idx + 9);
    if (lbl_802408E0 == 0) lbl_802408E0 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_802408E0;
    fn_80056738(m, str + 0x2E4, str + 0x30C, str + 0x334, idx);
    fn_80056B24(fn_1_21D5C4);
}
