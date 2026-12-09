// Engine unit .text 0x800614A8..0x800614BC: element compare through an offset.
#include "ig/ig_types.h"

extern "C" igS32 fn_800614A8(void* self, char* a, char* b) {
    igS32 off = *(igS32*)((char*)self + 8);
    return *(igS32*)(a + off) - *(igS32*)(b + off);
}
