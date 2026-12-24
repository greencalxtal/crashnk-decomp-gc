// ig unit .text 0x800CDF20-0x800CDF7C
// Engine unit (1 function): lazily creates the disable-stage handle at
// lbl_8023ABC0 from the name table at lbl_802102B0.
#include "ig/ig_types.h"

extern "C" {
igU32 fn_80054328(void* a, void* b, void* c, igS32 n);
extern igU32 lbl_8023ABC0;
extern igU8 lbl_802102B0[];
}

extern "C" igU32 fn_800CDF20() {
    igU8* tbl = lbl_802102B0;
    if (lbl_8023ABC0 == 0)
        lbl_8023ABC0 = fn_80054328(tbl + 0x78, tbl + 0x60, tbl + 0x6C, 3);
    return lbl_8023ABC0;
}
