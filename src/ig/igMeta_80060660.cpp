// Engine unit .text 0x80060660..0x80060784: igRawRefArrayMetaField registration.
#include "ig/ig_twins.h"

extern "C" void fn_80060554();
extern "C" void fn_800607E0();
extern "C" char lbl_801FB2D8[];

IG_GMO_FULL(igRawRefArrayMetaField_getMetaObject, lbl_80233920, fn_80060C64,
            fn_800607D0, fn_80060784, lbl_801FB2E0, 0x3C, 0, fn_80060554, 0,
            fn_800607E0, 0, lbl_801FB2D8)
