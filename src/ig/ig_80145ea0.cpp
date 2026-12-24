// ig unit .text 0x80145EA0-0x80145EFC
// Lazily built enum table of the third field of fn_80145D08's class.
#include "ig/ig_twins.h"

extern "C" char lbl_8021F648[];
extern "C" void* lbl_80242680;
extern "C" void* fn_80054328(void* name, void* keys, void* values, int count);

extern "C" void* fn_80145EA0() {
    char* tbl = lbl_8021F648;
    if (lbl_80242680 == 0)
        lbl_80242680 = fn_80054328(tbl + 0x50, tbl + 0x30, tbl + 0x40, 4);
    return lbl_80242680;
}
