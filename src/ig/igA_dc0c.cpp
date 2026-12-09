// Engine unit .text 0x8005DC0C..0x8005DC60: a named subclass constructor
// (1 function): base constructor, own vtable, two flags and a size.
#include "ig/ig_object.h"

extern "C" {
void fn_800614BC(void* self);
extern char lbl_801FAB58[];
}

extern "C" void* fn_8005DC0C(void* self) {
    fn_800614BC(self);
    *(void**)self = lbl_801FAB58;
    *(igU8*)((char*)self + 0x3C) = 1;
    *(igS32*)((char*)self + 0x38) = 0;
    *(igU16*)((char*)self + 0x14) = 4;
    return self;
}
