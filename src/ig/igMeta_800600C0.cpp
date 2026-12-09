// Engine unit .text 0x800600C0..0x800600E0: call wrapper.
#include "ig/ig_types.h"

extern "C" void fn_8005FF30();

extern "C" void fn_800600C0() {
    fn_8005FF30();
}
