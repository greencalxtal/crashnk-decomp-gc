// ig unit .text 0x8003AAE4-0x8003AB58: append a table entry (grow the vector when full) and return its data pointer.
#include "ig/ig_object.h"

extern "C" {
void fn_800282F4(void* vec, igS32 n, igS32 elem);
extern void* lbl_801F6200;
}

extern "C" void* fn_8003AAE4(void* self) {
    char* s = (char*)self;
    igS32 n = *(igS32*)(s + 0x8);
    if (n >= *(igS32*)(s + 0xC))
        fn_800282F4(self, n + 1, 4);
    else
        *(igS32*)(s + 0x8) = n + 1;
    *(void**)(*(char**)(s + 0x10) + n * 4) = lbl_801F6200;
    return *(void**)(s + 0x10);
}
