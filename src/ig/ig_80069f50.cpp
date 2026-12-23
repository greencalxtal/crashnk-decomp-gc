// Engine unit .text 0x80069F50..0x80069F9C: constructor of a small engine
// object: runs the base constructor fn_800614BC, then sets its vtable, the
// 16-bit field at +0x14 (4) and the flag at +0x35 (1). Returns the object.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FC530[]; // vtable
void fn_800614BC(void* self);
}

extern "C" void* fn_80069F50(void* self) {
    fn_800614BC(self);
    *(void**)self = lbl_801FC530;
    *(igS16*)((igU8*)self + 0x14) = 4;
    *((igU8*)self + 0x35) = 1;
    return self;
}
