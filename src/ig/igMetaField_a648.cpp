// Engine unit .text 0x8005A648..0x8005A7D0: forwards meta-field operations to
// the engine meta object (each takes the field as its first argument).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* fn_8005A8B4(void* self);

extern "C" void* fn_8005A648(void* self, void* value) {
    return ((igObjectVt*)fn_8005A8B4(self))->v0x0B4(value);
}

extern "C" void* fn_8005A688(void* self, void* a, void* b) {
    return ((igObjectVt2*)fn_8005A8B4(self))->v0x0B8(a, b);
}

extern "C" void* fn_8005A6D8(void* self, void* a, void* b) {
    return ((igObjectVt2*)fn_8005A8B4(self))->v0x0BC(a, b);
}

extern "C" void* fn_8005A728(void* self, void* a, void* b) {
    return ((igObjectVt2*)fn_8005A8B4(self))->v0x0C4(a, b);
}

extern "C" void* fn_8005A778(void* self, void* a, void* b, void* c) {
    return ((igObjectVt3*)fn_8005A8B4(self))->v0x0C8(a, b, c);
}
