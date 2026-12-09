// Engine unit .text 0x800552B0..0x800552E0: calls a vtable slot.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igU16 fn_800552B0(void* self) {
    return (igU16)(igU32)((igObjectVt0*)self)->v0x058();
}
