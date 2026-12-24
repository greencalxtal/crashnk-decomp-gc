// ig unit .text 0x800CDFD8-0x800CE068
// Engine unit (1 function): fills a 31-float block: 29 entries with one default,
// the last two with a second default.
#include "ig/ig_types.h"

extern "C" {
extern igF32 lbl_801E7350;
extern igF32 lbl_801E7354;
}

extern "C" void fn_800CDFD8(igF32* p) {
    for (igS32 i = 0; i < 29; i++)
        p[i] = lbl_801E7350;
    p[29] = lbl_801E7354;
    p[30] = lbl_801E7354;
}
