// Engine unit .text 0x8005DEB8..0x8005DFE0: class registration.
#include "ig/ig_twins.h"

extern "C" void fn_8005DDC4();
extern "C" void fn_8005DD0C();
extern "C" void fn_8005DFF0();
extern "C" char lbl_801FAC40[];

IG_GMO_FULL_NOSETUP(fn_8005DEB8, lbl_80233850, fn_80061580, fn_80053EF8,
                    fn_8005DFE0, lbl_801FAC48, 0x40, 0, fn_8005DDC4,
                    fn_8005DD0C, fn_8005DFF0, 0, lbl_801FAC40)
