// Engine unit .text 0x80061580..0x80061698: class registration.
#include "ig/ig_twins.h"

extern "C" void fn_800616A8();
extern "C" char lbl_801FB640[];

IG_GMO_FULL_NOSETUP(fn_80061580, lbl_80233940, igMetaField_getMetaObject,
                    fn_8001F6B0, fn_80061698, lbl_801FB648, 0x38, 1, 0, 0,
                    fn_800616A8, 0, lbl_801FB640)
