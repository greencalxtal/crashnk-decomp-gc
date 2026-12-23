// main_rel unit .text 0x212824-0x2128D4
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

extern "C" u32 lbl_1_bss_5D520;

extern "C" {
void fn_80031D30(void* field, const char* name);
void fn_1_2110A0();
}

struct MetaS16 {
    u8 pad0[0x14];
    short f14;
};

#pragma opt_propagation off
extern "C" void fn_1_212824() {
    u32& slot = lbl_1_bss_5D520;
    u32 current = slot;
    void* m = (void*)current;
    char* str = lbl_1_data_2F010;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xD7C, 3);
    MetaS16* m16 = (MetaS16*)fn_80056674(m, idx + 1);
    m16->f14 = 0x26C;
    u8* f = fn_80056674(m, idx + 2);
    fn_80031D30(f, str + 0xDD8);
    *(void (**)())(f + 0x34) = fn_1_2110A0;
    fn_80056738(m, str + 0xDB4, str + 0xDC0, str + 0xDCC, idx);
}
#pragma opt_propagation reset
