// REL unit .text 0x20BBDC..0x20BCCC: meta field registration of the env texture container.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
void fn_80031D30(void* field, void* arg);
#pragma opt_propagation off
void fn_1_X0020B770();
extern void* lbl_1_bss_5CA2C[];  // meta object
extern u32 lbl_80239688;
extern char lbl_1_data_2E600[];

void fn_1_X0020BBDC() {
    char* str = lbl_1_data_2E600;
    void* m = lbl_1_bss_5CA2C[0];
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x1F8, 2);
    u8* f = fn_80056674(m, idx);
    if (lbl_80239688 == 0) lbl_80239688 = fn_800575B0(lbl_802329D0->f34);
    *(u32*)(f + 0x38) = lbl_80239688;
    *(u32*)(f + 0x40) = 2;
    f = fn_80056674(m, idx + 1);
    fn_80031D30(f, str + 0x238);
    *(void**)(f + 0x34) = (void*)fn_1_X0020B770;
    fn_80056738(m, str + 0x220, str + 0x228, str + 0x230, idx);
}
}
