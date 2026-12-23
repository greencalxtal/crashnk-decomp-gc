// REL unit .text 0x17D794..0x17D848: fn_1_17D794.
// Registers three slots on the meta object held in lbl_1_bss_49738: the byte
// at +0x26 of the slots at index count, count+1 and count+2 is cleared, then a
// field group at lbl_1_data_1E678 + 0x2A0/0x2AC/0x2B8 is attached with count as
// its value. count is the return of fn_80056B18.

#include "rel/twins.h"

extern "C" {
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, const void* a, const void* b, const void* c, s32 value);
extern void* lbl_1_bss_49738;
extern char lbl_1_data_1E678;
}

extern "C" void fn_1_17D794() {
    void* meta = lbl_1_bss_49738;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, &lbl_1_data_1E678 + 0x268, 3);
    ((u8*)fn_80056674(meta, count))[0x26] = 0;
    ((u8*)fn_80056674(meta, count + 1))[0x26] = 0;
    ((u8*)fn_80056674(meta, count + 2))[0x26] = 0;
    fn_80056738(meta, &lbl_1_data_1E678 + 0x2A0, &lbl_1_data_1E678 + 0x2AC,
                &lbl_1_data_1E678 + 0x2B8, count);
}
