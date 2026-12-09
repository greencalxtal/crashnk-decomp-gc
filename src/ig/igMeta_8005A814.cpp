// Engine unit .text 0x8005A814..0x8005A858: forwards a value to a vtable slot.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* fn_8005A8B4(void* self);

extern "C" void fn_8005A814(void* self, void* value) {
    if (value) {
        void* object = fn_8005A8B4(self);
        ((igObjectVt*)object)->v0x0E4(value);
    }
}
