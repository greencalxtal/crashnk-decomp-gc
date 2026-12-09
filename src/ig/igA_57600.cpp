// Engine unit .text 0x80057600..0x80057644: constructor of the igObject-derived
// class whose vtable is lbl_801FA1D8 (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FA1D8[];
void __ct__8igObjectFv(void* self);
}

extern "C" void* fn_80057600(void* self) {
    __ct__8igObjectFv(self);
    *(void**)self = (void*)lbl_801FA1D8;
    *(void**)((char*)self + 0x1C) = 0;
    return self;
}
