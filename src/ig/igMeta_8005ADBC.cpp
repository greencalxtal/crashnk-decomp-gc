// Engine unit .text 0x8005ADBC..0x8005ADD4: increments a reference count.
#include "ig/ig_object.h"

extern "C" void fn_8005ADBC(void* self, igObject* object) {
    if (object)
        object->addRef();
}
