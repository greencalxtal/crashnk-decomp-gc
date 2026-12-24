// ig unit .text 0x800CDEC4-0x800CDF20
// Engine unit (1 function): lazily creates the 3-entry multitexture handle at
// lbl_8023ABB8 from the name table at lbl_80210208.
#include "ig/ig_types.h"

extern "C" {
igU32 fn_80054328(void* a, void* b, void* c, igS32 n);
extern igU32 lbl_8023ABB8;
extern igU8 lbl_80210208[];
}

extern "C" igU32 fn_800CDEC4() {
    igU8* tbl = lbl_80210208;
    if (lbl_8023ABB8 == 0)
        lbl_8023ABB8 = fn_80054328(tbl + 0x90, tbl + 0x78, tbl + 0x84, 3);
    return lbl_8023ABB8;
}
