// Engine unit .text 0x800558D4..0x80055900: calls a vtable slot, passing its
// arguments through.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igS32 fn_800558D4(void* self, void* a, void* b) {
    return (igS32)((igObjectVt2*)self)->v0x0A8(a, b);
}
