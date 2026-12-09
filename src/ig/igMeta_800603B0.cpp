// Engine unit .text 0x800603B0..0x80060420: resizes an array through a vtable slot.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* lbl_80233934;
extern "C" void fn_80060C3C();

extern "C" void fn_800603B0(void* self, void* dst, igS32 count) {
    igS32 elementSize = *(igS32*)((char*)self + 0x38);
    if (!lbl_80233934)
        fn_80060C3C();
    ((igObjectVt2*)lbl_80233934)->v0x0C4(dst, (void*)(count * elementSize));
}
