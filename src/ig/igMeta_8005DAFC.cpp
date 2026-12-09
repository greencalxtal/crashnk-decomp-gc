// Engine unit .text 0x8005DAFC..0x8005DB10: element compare through an offset.
#include "ig/ig_types.h"

extern "C" igS32 fn_8005DAFC(void* self, char* a, char* b) {
    igS32 off = *(igS32*)((char*)self + 8);
    return *(igS32*)(a + off) - *(igS32*)(b + off);
}
