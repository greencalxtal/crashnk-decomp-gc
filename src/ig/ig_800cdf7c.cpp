// ig unit .text 0x800CDF7C-0x800CDFD8
// Engine unit (1 function): lazily creates the previous-stage-output argument
// handle at lbl_8023ABC8 from the name table at lbl_80210340.
#include "ig/ig_types.h"

extern "C" {
igU32 fn_80054328(void* a, void* b, void* c, igS32 n);
extern igU32 lbl_8023ABC8;
extern igU8 lbl_80210340[];
}

extern "C" igU32 fn_800CDF7C() {
    igU8* tbl = lbl_80210340;
    if (lbl_8023ABC8 == 0)
        lbl_8023ABC8 = fn_80054328(tbl + 0xB8, tbl + 0x98, tbl + 0xA8, 4);
    return lbl_8023ABC8;
}
