// Engine unit .text 0x800558A8..0x800558D4: calls a vtable slot.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_800558A8(void* self) {
    ((igObjectVt0*)self)->v0x0A8();
}
