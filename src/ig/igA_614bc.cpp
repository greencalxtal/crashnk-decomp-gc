// Engine unit .text 0x800614BC..0x80061504: base constructor of the
// 0x36-byte class with two byte flags (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_80054A14(void* self);
extern char lbl_801FB55C[];
}

extern "C" void* fn_800614BC(void* self) {
    fn_80054A14(self);
    *(void**)self = lbl_801FB55C;
    *(igU8*)((char*)self + 0x34) = 0;
    *(igU8*)((char*)self + 0x35) = 0;
    return self;
}
