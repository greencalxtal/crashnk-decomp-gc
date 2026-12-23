// main_rel unit .text 0x1E388C-0x1E3958

#include "rel/vv_particle.h"

extern "C" {
extern void* lbl_1_bss_55908;
extern char lbl_1_data_292E0[];
extern u32 lbl_80233B44;
void fn_8006D7D4();
}

struct ColorField {
    u8 pad0[0x14];
    unsigned short f14;
    u8 pad16[0x24 - 0x16];
    u8 f24;
    u8 pad25[0x38 - 0x25];
    u32 f38;
    u32 f3C;
};

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1E388C() {
    void* m = loadSlot(&lbl_1_bss_55908);
    char* str = lbl_1_data_292E0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x418, 2);
    ColorField* f = (ColorField*)fn_80056674(m, idx);
    if (lbl_80233B44 == 0) fn_8006D7D4();
    f->f3C = lbl_80233B44;
    f->f38 = 0x20;
    f->f24 = 3;
    f = (ColorField*)fn_80056674(m, idx + 1);
    f->f14 = 8;
    fn_80056738(m, str + 0x438, str + 0x440, str + 0x448, idx);
}
#pragma opt_propagation reset
