// REL unit .text 0x1E2980..0x1E2AA0: meta field registration.
#include "rel/vv_reg_55528.h"

extern "C" {
extern void* lbl_1_bss_558E0;
extern u32 lbl_80242688;
extern u32 lbl_1_bss_558EC;
}

#pragma opt_propagation off
extern "C" void fn_1_1E2980() {
    void* m = regSlot(&lbl_1_bss_558E0);
    char* str = lbl_1_data_292E0;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x2E4, 2);
    SceneField* f;
    f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_80242688);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_1_bss_558EC);
    f->f34 = 1;
    fn_80056738(m, str + 0x314, str + 0x31C, str + 0x324, idx);
}
