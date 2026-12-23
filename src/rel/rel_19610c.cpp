// REL unit .text 0x19610C..0x1961D8: init hook of the class in the 0x4A248 slot (fields 0xE20..0xE38).
#include "rel/vv_fire.h"

struct MField {
    u8 pad0[0x34];
    u8 f34;         // 0x34
    u8 pad35[3];
    u32 f38;        // 0x38
};

extern "C" {
extern FRt* lbl_1_bss_4A248;
extern u32 lbl_80233838;
extern char lbl_1_data_20160[];
}

// Cached value: set once from the global lbl_802329D0 (field 0x34).
extern "C" void fn_1_19610C() {
    FRt* meta = lbl_1_bss_4A248;
    const char* d = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta);
    fn_800566BC(meta, d + 0xE20, 1);
    MField* f = (MField*)fn_80056674(meta, idx);
    if (lbl_80233838 == 0) {
        lbl_80233838 = fn_800575B0(lbl_802329D0->f34);
    }
    f->f38 = lbl_80233838;
    f->f34 = 1;
    fn_80056738(meta, d + 0xE30, d + 0xE34, d + 0xE38, idx);
}
