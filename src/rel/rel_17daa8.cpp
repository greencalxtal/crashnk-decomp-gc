// REL unit .text 0x17DAA8..0x17DB04: fn_1_17DAA8.
// Lazily builds the table at lbl_1_bss_4975C from three tables in
// lbl_1_data_1E678 (fn_80054328, count 3) and returns it.

#include "rel/twins.h"

extern "C" {
u32 fn_80054328(void* a, void* b, void* c, s32 n);
extern u32 lbl_1_bss_4975C;
extern char lbl_1_data_1E678;
}

extern "C" u32 fn_1_17DAA8() {
    if (lbl_1_bss_4975C == 0) {
        lbl_1_bss_4975C = fn_80054328(&lbl_1_data_1E678 + 0x330, &lbl_1_data_1E678 + 0x318,
                                      &lbl_1_data_1E678 + 0x324, 3);
    }
    return lbl_1_bss_4975C;
}
