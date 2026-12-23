// REL unit .text 0x17EA18..0x17EB38: fn_1_17EA18, field registration.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
extern void* lbl_1_bss_497F8;
extern u32 lbl_1_bss_49758;
extern u32 lbl_8023ECA0;
extern char lbl_1_data_1E678[];
}

// Lazily created type id.
static inline u32 typeId(u32& id) {
    if (id == 0) id = fn_800575B0(lbl_802329D0->f34);
    return id;
}

extern "C" void fn_1_17EA18() {
    void* m = lbl_1_bss_497F8;
    u8* str = (u8*)lbl_1_data_1E678;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, (char*)(str + 0x7FC), 2);
    u8* f = fn_80056674(m, idx);
    *(u32*)(f + 0x38) = typeId(lbl_1_bss_49758);
    f[0x34] = 1;
    f = fn_80056674(m, idx + 1);
    *(u32*)(f + 0x38) = typeId(lbl_8023ECA0);
    f[0x34] = 1;
    fn_80056738(m, (char*)(str + 0x820), (char*)(str + 0x828), (char*)(str + 0x830), idx);
}
