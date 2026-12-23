// REL unit .text 0x20B544..0x20B690: fn_1_20B544 (lazy meta class registration).
#include "rel/vv_particle.h"

extern "C" {
void igVisualAttribute_getMetaObject();
void fn_1_1E6BB4();
void fn_1_20B690();
void fn_1_20B49C();
void fn_1_X0020B6E4();
extern char lbl_1_data_2E710[];
extern u8 lbl_1_bss_5C6B0[];
}

// Meta registry of this TU: flag +0x331, static local guard +0x332, slots after.
struct Pool5C6B0 {
    u8 pad0[0x331];
    u8 flag;  // 0x331
    s8 guard;  // 0x332
};

extern "C" void fn_1_20B544(Ref* out) {
    Pool5C6B0* b = (Pool5C6B0*)lbl_1_bss_5C6B0;
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
    Ref r = fn_80057240(0, lbl_1_bss_5C6B0 + 0x368, (void*)igVisualAttribute_getMetaObject, (void*)fn_1_1E6BB4, (void*)fn_1_20B690,
                        lbl_1_data_2E710, 0x10, (void*)fn_1_20B49C, 0, (void*)fn_1_X0020B6E4, 0, 0);
    *out = r;
}
