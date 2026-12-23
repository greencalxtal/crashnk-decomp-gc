// REL unit .text 0x18CC30..0x18CC8C: lazily creates the table at bss 4A108
// with fn_80054328 (three tables at lbl_1_data_20160 +0x758/+0x764/+0x770, count 3).
#include "ig/ig_twins.h"

extern "C" igU32 lbl_1_bss_4A108;
extern "C" char lbl_1_data_20160[];
extern "C" igU32 fn_80054328(void* a, void* b, void* c, igS32 n);

extern "C" igU32 fn_1_18CC30() {
    char* base = lbl_1_data_20160;
    if (lbl_1_bss_4A108 == 0)
        lbl_1_bss_4A108 = fn_80054328(base + 0x770, base + 0x758, base + 0x764, 3);
    return lbl_1_bss_4A108;
}
