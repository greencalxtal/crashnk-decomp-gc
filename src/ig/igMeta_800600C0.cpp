// Engine unit .text 0x800600C0..0x800600E0: call wrapper.
#include "ig/ig_types.h"

extern "C" void fn_8005FF30(void* self);

extern "C" void fn_800600C0(void* self) {
    fn_8005FF30(self);
}
