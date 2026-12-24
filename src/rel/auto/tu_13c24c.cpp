// main_rel unit .text 0x13C24C-0x13C280
//
// True when virtual slot 0x90 returns zero.

#include "vvfs.h"

extern "C" int fn_1_13C24C(void* self) {
    return ((VVFs*)self)->v90() == 0 ? 1 : 0;
}
