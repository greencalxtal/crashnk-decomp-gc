// ig unit .text 0x8004AB30-0x8004AB98
// Engine unit: the malloc pool class's registration counter.
#include "ig/ig_types.h"

extern "C" {
extern igU8 lbl_80233418;
void fn_8004E108(void* arg0, igU8 old, igU8* ptr);
void fn_8004E128(void* arg0, igU8 old, igU8* ptr);
}

extern "C" void fn_8004AB30(void* arg0) {
    igU8 old = lbl_80233418;
    lbl_80233418 = old + 1;
    fn_8004E108(arg0, old, &lbl_80233418);
}

extern "C" void fn_8004AB64(void* arg0) {
    igU8 old = lbl_80233418;
    lbl_80233418 = old - 1;
    fn_8004E128(arg0, old, &lbl_80233418);
}
