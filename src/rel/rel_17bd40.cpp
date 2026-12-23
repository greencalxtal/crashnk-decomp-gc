// REL unit .text 0x17BD40..0x17BE60: registers two entries of the class table with the
// meta slot lookup (fn_80056B18 / fn_80056674), creating the shared ids once, then
// hands both slots to fn_80056738.
//
// EQUIVALENT, not matching: same calls and argument order as retail; register
// allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern void* lbl_1_bss_496F0;
extern char lbl_1_data_1E678[];
extern void* lbl_1_bss_49710;
extern void* lbl_80239940;
}

extern "C" void fn_1_17BD40() {
    void* meta = lbl_1_bss_496F0;
    u8* base = (u8*)lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x40), 3);
    void* slot = fn_80056674(meta, idx);
    if (!lbl_1_bss_49710) lbl_1_bss_49710 = (void*)fn_800575B0(*(u32*)((u8*)lbl_802329D0 + 0x34));
    put(slot, 0x38, (u32)lbl_1_bss_49710);
    ((u8*)slot)[0x34] = 1;
    slot = fn_80056674(meta, idx + 1);
    if (!lbl_80239940) lbl_80239940 = (void*)fn_800575B0(*(u32*)((u8*)lbl_802329D0 + 0x34));
    put(slot, 0x38, (u32)lbl_80239940);
    ((u8*)slot)[0x34] = 1;
    fn_80056738(meta, base + 0x88, base + 0x94, base + 0xA0, idx);
}
