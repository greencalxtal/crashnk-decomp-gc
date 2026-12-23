// REL unit .text 0x17B5C0..0x17B68C: registers one field of the class table: looks up
// the meta slot (fn_80056B18 / fn_80056674), creates the shared id once and hands
// the slot to fn_80056738.
//
// EQUIVALENT, not matching: same calls and argument order as retail; register
// allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern void* lbl_1_bss_4929C;
extern char lbl_1_data_1E400[];
extern void* lbl_80239990;
}

extern "C" void fn_1_17B5C0() {
    void* meta = lbl_1_bss_4929C;
    u8* base = (u8*)lbl_1_data_1E400;
    s32 idx = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x2C), 1);
    void* slot = fn_80056674(meta, idx);
    if (!lbl_80239990) lbl_80239990 = (void*)fn_800575B0(*(u32*)((u8*)lbl_802329D0 + 0x34));
    put(slot, 0x38, (u32)lbl_80239990);
    ((u8*)slot)[0x34] = 1;
    fn_80056738(meta, base + 0x3C, base + 0x40, base + 0x44, idx);
}
