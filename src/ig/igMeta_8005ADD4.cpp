// Engine unit .text 0x8005ADD4: releases an object reference.
#include "ig/ig_object.h"

extern "C" void fn_8005ADD4(void* self, igObject* object) {
    if (object)
        object->release();
}
