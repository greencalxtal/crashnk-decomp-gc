// Engine unit .text 0x800617B8..0x800617F0: resets the object and resizes its
// sub-list (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_80058A58(void* self);
void fn_8005BAB8(void* self, igS32 newCount);
}

extern "C" void fn_800617B8(void* self) {
    fn_80058A58(self);
    fn_8005BAB8(*(void**)((char*)self + 8), 0x100);
}
