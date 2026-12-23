// REL unit .text 0x195DE8..0x195E80: init hook of the class in the 0x4A23C slot (fields 0xD90..0xDA4).
#include "rel/vv_fire.h"

struct MField {
    u8 pad0[0x34];
    u8 f34;         // 0x34
    u8 pad35[3];
    u32 f38;        // 0x38
};

extern "C" {
extern FRt* lbl_1_bss_4A23C;
extern u32 lbl_802337FC;
extern char lbl_1_data_20160[];
}

extern "C" void fn_1_195DE8() {
    FRt* meta = lbl_1_bss_4A23C;
    const char* d = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta);
    fn_800566BC(meta, d + 0xD90, 1);
    MField* f = (MField*)fn_80056674(meta, idx);
    f->f38 = lbl_802337FC;
    f->f34 = 1;
    fn_80056738(meta, d + 0xD9C, d + 0xDA0, d + 0xDA4, idx);
}
