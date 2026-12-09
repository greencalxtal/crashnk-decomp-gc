// Engine unit .text 0x800558D4..0x80055900: calls a vtable slot.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_800558D4(void* self) {
    ((igObjectVt0*)self)->v0x0A8();
}
