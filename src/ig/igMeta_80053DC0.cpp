// Engine unit .text 0x80053DC0..0x80053EE8: class registration.
#include "ig/ig_twins.h"

extern "C" void fn_80053C98();
extern "C" void fn_80053BE0();
extern "C" void fn_80053F08();
extern "C" char lbl_801F9C38[];

IG_GMO_FULL_NOSETUP(fn_80053DC0, lbl_802335B0, fn_80061580, fn_80053EF8,
                    fn_80053EE8, lbl_801F9C40, 0x4C, 0, fn_80053C98,
                    fn_80053BE0, fn_80053F08, 0, lbl_801F9C38)
