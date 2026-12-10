// Engine unit .text 0x8005A998..0x8005AA54: reference-counted assignment of a
// converted object into an out slot (fn_8005A998).
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" void fn_8005A998(igObject** out, igObject* a1, igS32 a2) {
    igObject* object = fn_8005A4DC(a1, a2);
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
