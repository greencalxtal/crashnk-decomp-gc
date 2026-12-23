// REL unit .text 0x1964D4..0x1965A0: init hook of the class in the 0x4A250 slot (fields 0xE50..0xE68).
#include "rel/vv_fire.h"

struct MField {
    u8 pad0[0x34];
    u8 f34;         // 0x34
    u8 pad35[3];
    u32 f38;        // 0x38
};

extern "C" {
extern FRt* lbl_1_bss_4A250;
extern u32 lbl_80233838;
extern char lbl_1_data_20160[];
}

// Cached value: set once from the global lbl_802329D0 (field 0x34).
extern "C" void fn_1_1964D4() {
    FRt* meta = lbl_1_bss_4A250;
    const char* d = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta);
    fn_800566BC(meta, d + 0xE50, 1);
    MField* f = (MField*)fn_80056674(meta, idx);
    if (lbl_80233838 == 0) {
        lbl_80233838 = fn_800575B0(lbl_802329D0->f34);
    }
    f->f38 = lbl_80233838;
    f->f34 = 1;
    fn_80056738(meta, d + 0xE60, d + 0xE64, d + 0xE68, idx);
}
