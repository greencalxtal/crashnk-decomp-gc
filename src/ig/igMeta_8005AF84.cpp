// Engine unit .text 0x8005AF84..0x8005AFF4: assigns a reference-counted slot.
#include "ig/ig_object.h"

extern "C" void fn_8005AF84(void* self, igObject* value) {
    if (value)
        value->addRef();
    igObject* old = *(igObject**)((char*)self + 0x18);
    if (old)
        old->release();
    *(igObject**)((char*)self + 0x18) = value;
}
