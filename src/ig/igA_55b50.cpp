// Engine unit .text 0x80055B50..0x80055B94: constructor of the 0xC-byte
// igObject-derived class whose vtable is lbl_801F9E10 (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F9E10[];
void __ct__8igObjectFv(void* self);
}

extern "C" void* fn_80055B50(void* self) {
    __ct__8igObjectFv(self);
    *(void**)self = (void*)lbl_801F9E10;
    *(void**)((char*)self + 0xC) = 0;
    return self;
}
