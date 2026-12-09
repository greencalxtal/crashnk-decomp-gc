// Engine unit .text 0x800609C8..0x80060A0C: constructor tail of a small class.
#include "ig/ig_types.h"

extern "C" void fn_800614BC(void*);
extern "C" char lbl_801FB320[];

extern "C" void* fn_800609C8(void* self) {
    fn_800614BC(self);
    *(void**)self = lbl_801FB320;
    *(igU16*)((char*)self + 0x14) = 4;
    return self;
}
