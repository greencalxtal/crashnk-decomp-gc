// Engine unit .text 0x800DD76C-0x800DD7C8 (fn_800DD76C): lazily creates the
// shared table object lbl_8023AD58 through fn_80054328 and returns it.
// Same shape as fn_8014A310.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_80211728[];
extern void* lbl_8023AD58;
void* fn_80054328(void* a, void* b, void* c, igS32 n);
}

extern "C" void* fn_800DD76C() {
    char* tbl = lbl_80211728;
    if (lbl_8023AD58 == 0)
        lbl_8023AD58 = fn_80054328(tbl + 0x198, tbl + 0x140, tbl + 0x16C, 11);
    return lbl_8023AD58;
}
