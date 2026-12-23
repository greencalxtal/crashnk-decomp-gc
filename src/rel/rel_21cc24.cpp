// REL unit: fn_1_21CC24, vvEArcGroup meta field registration.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
void fn_8003A1D4(FField* field, float v);
void fn_80071A18(FField* field, u32 v);
void fn_80056B24(void (*hook)());
void fn_1_21CF68();
extern char lbl_1_data_31308[];
extern float lbl_1_rodata_17888;
extern float lbl_1_rodata_1788C;
extern float lbl_1_rodata_17890;
extern FRt* lbl_1_bss_5E4E8[];
extern u32 lbl_80239380;
extern u32 lbl_802392C8;
extern u32 lbl_802422E8;
extern u32 lbl_1_bss_5E54C;
extern u32 lbl_1_bss_5E4A8;
extern u32 lbl_80239928;
}

struct ArcField {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27[0x34 - 0x27];
    u8 f34;
    u8 pad35[3];
    u32 f38;
};

static inline void setType(ArcField* f, u32* cache) {
    if (*cache == 0) *cache = fn_800575B0(lbl_802329D0->f34);
    f->f38 = *cache;
    f->f34 = 1;
}

#pragma opt_propagation off
extern "C" void fn_1_21CC24() {
    char* str = lbl_1_data_31308;
    FRt* m = lbl_1_bss_5E4E8[0];
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x134, 0xD);
    fn_8003A1D4((FField*)fn_80056674(m, idx), lbl_1_rodata_17888);
    fn_80071A18((FField*)fn_80056674(m, idx + 1), 1);
    fn_80071A18((FField*)fn_80056674(m, idx + 2), 1);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 3), lbl_1_rodata_1788C);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 4), lbl_1_rodata_17890);
    fn_8003A1D4((FField*)fn_80056674(m, idx + 5), lbl_1_rodata_17890);
    ((ArcField*)fn_80056674(m, idx + 6))->f26 = 0;
    ArcField* f = (ArcField*)fn_80056674(m, idx + 7);
    setType(f, &lbl_80239380);
    f->f26 = 0;
    f = (ArcField*)fn_80056674(m, idx + 8);
    setType(f, &lbl_802392C8);
    f->f26 = 0;
    setType((ArcField*)fn_80056674(m, idx + 9), &lbl_802422E8);
    setType((ArcField*)fn_80056674(m, idx + 10), &lbl_1_bss_5E54C);
    setType((ArcField*)fn_80056674(m, idx + 11), &lbl_1_bss_5E4A8);
    f = (ArcField*)fn_80056674(m, idx + 12);
    setType(f, &lbl_80239928);
    f->f26 = 0;
    fn_80056738(m, str + 0x1F0, str + 0x224, str + 0x258, idx);
    fn_80056B24(fn_1_21CF68);
}
