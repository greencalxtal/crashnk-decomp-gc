// Engine unit .text 0x80053B9C..0x80053BE0: constructor of an igObject-derived
// class (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F9B50[];
void fn_8006151C(void* self);
}

extern "C" void* fn_80053B9C(void* self) {
    fn_8006151C(self);
    *(void**)self = (void*)lbl_801F9B50;
    *(void**)((char*)self + 0x48) = 0;
    return self;
}
