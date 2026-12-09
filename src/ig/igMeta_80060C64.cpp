// Engine unit .text 0x80060C64..0x80060D84: class registration.
#include "ig/ig_twins.h"

extern "C" void fn_80060B70();
extern "C" void fn_80060AB8();
extern "C" char lbl_801FB408[];

IG_GMO_FULL_NOSETUP(fn_80060C64, lbl_80233930, fn_80061580, fn_80053EF8,
                    fn_80060D84, lbl_801FB410, 0x38, 0, fn_80060B70,
                    fn_80060AB8, 0, 0, lbl_801FB408)
