// Engine unit .text 0x8005CCA4..0x8005CD10: releases every element of an array.
#include "ig/ig_types.h"

extern "C" void fn_80059354(void*);

extern "C" void fn_8005CCA4(void* self, char* base) {
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        void* element = *(void**)(base + *(igS32*)((char*)self + 8) + i * 4);
        if (element)
            fn_80059354(element);
    }
}
