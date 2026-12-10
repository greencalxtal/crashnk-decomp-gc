// Engine unit .text 0x8005A8D8..0x8005A998: reference-counted assignment of a
// created object into an out slot (fn_8005A8D8).
#include "ig/ig_object.h"

extern "C" void* fn_8005A548(void* self, void* pool, igS32 flag);

extern "C" void fn_8005A8D8(igObject** out, void* a1, void* a2, igS32 a3) {
    igObject* object = (igObject*)fn_8005A548(a1, a2, a3);
    if (object)
        object->addRef();
    if (object)
        object->release();
    *out = object;
    igObject* stored = *out;
    if (stored)
        stored->addRef();
    if (object)
        object->release();
}
