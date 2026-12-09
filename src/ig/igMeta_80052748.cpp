// Engine unit .text 0x80052748..0x80052764: stores a helper in a class slot.
#include "ig/ig_types.h"

extern "C" void* lbl_80233500;
extern "C" void fn_8001C69C();

extern "C" void fn_80052748() {
    *(void**)((char*)lbl_80233500 + 0x3C) = (void*)fn_8001C69C;
}
