// Engine unit .text 0x8005D798..0x8005D7C8: releases an array element.
#include "ig/ig_types.h"

extern "C" void fn_80059354(void*);

extern "C" void fn_8005D798(void* self, igS32 offset) {
    void* element = *(void**)((char*)offset + *(igS32*)((char*)self + 8));
    if (element)
        fn_80059354(element);
}
