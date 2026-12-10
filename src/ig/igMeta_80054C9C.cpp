// Engine unit .text 0x80054C9C..0x80054CEC: copies a serialized value into
// the element buffer of a meta field (fn_80054C9C).
#include "ig/ig_object.h"

extern "C" void fn_80054C0C(void* self);
extern "C" void* memcpy(void* dst, const void* src, unsigned size);

extern "C" void fn_80054C9C(void* self, void* source) {
    fn_80054C0C(self);
    if (source)
        memcpy(*(void**)((char*)self + 0x20), source, *(igU16*)((char*)self + 0x14));
}
