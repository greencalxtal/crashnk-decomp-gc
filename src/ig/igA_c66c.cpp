// Engine unit .text 0x8005C66C..0x8005C704: ref-counted element setter at a
// meta-field offset (1 function).
#include "ig/ig_object.h"

extern "C" void fn_8005C66C(void* self, void* data, igS32 index, igObject* value) {
    igObject* old = ((igObject**)((char*)data + *(igS32*)((char*)self + 8)))[index];
    if (*(igU8*)((char*)self + 0x3C)) {
        if (value)
            value->addRef();
        if (old)
            old->release();
    }
    ((igObject**)((char*)data + *(igS32*)((char*)self + 8)))[index] = value;
}
