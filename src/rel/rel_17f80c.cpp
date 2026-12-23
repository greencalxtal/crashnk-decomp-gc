// REL unit .text 0x17F80C..0x17F92C: fn_1_17F80C, field registration.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
extern void* lbl_1_bss_49810;
extern u32 lbl_1_bss_4981C;
extern u32 lbl_80232AF0;
extern char lbl_1_data_1E678[];
}

// Lazily created type id.
static inline u32 typeId(u32& id) {
    if (id == 0) id = fn_800575B0(lbl_802329D0->f34);
    return id;
}

extern "C" void fn_1_17F80C() {
    void* m = lbl_1_bss_49810;
    u8* str = (u8*)lbl_1_data_1E678;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, (char*)(str + 0x8A4), 2);
    u8* f = fn_80056674(m, idx);
    *(u32*)(f + 0x38) = typeId(lbl_1_bss_4981C);
    f[0x34] = 1;
    f = fn_80056674(m, idx + 1);
    *(u32*)(f + 0x38) = typeId(lbl_80232AF0);
    f[0x34] = 1;
    fn_80056738(m, (char*)(str + 0x8CC), (char*)(str + 0x8D4), (char*)(str + 0x8DC), idx);
}
