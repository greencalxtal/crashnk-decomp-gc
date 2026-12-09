// Engine unit .text 0x80063DBC..0x80063ED8: class registration.
#include "ig/ig_twins.h"

extern "C" void fn_80063CFC();
extern "C" char lbl_801FB900[];

IG_GMO_FULL(fn_80063DBC, lbl_80233968, igObjectList_getMetaObject,
            fn_80023988, fn_80063ED8, lbl_801FB908, 0x14, 0, fn_80063CFC, 0,
            0, 0, lbl_801FB900)
