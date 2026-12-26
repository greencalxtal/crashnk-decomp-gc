// Engine unit .text 0x80052E84..0x80052EE0: releases the pooled block an
// object slot points at and clears the slot.
#include "ig/ig_types.h"

extern "C" void fn_80052F8C(void* self, char*);
extern "C" void fn_8004B2E0(void* ptr);

extern "C" void fn_80052E84(void* self, char* base) {
    if (*(igU8*)((char*)self + 0x35)) {
        fn_80052F8C(self, base);
        fn_8004B2E0(*(void**)(base + *(igU32*)((char*)self + 8)));
        *(void**)(base + *(igU32*)((char*)self + 8)) = 0;
    }
}
