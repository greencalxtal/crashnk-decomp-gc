// Engine unit .text 0x8005F0E8..0x8005F204: class registration.
#include "ig/ig_twins.h"

extern "C" void fn_8005F028();
extern "C" char lbl_801FAE80[];

IG_GMO_FULL(fn_8005F0E8, lbl_802338E8, igObjectList_getMetaObject,
            fn_80023988, fn_8005F204, lbl_801FAE88, 0x14, 0, fn_8005F028, 0,
            0, 0, lbl_801FAE80)
