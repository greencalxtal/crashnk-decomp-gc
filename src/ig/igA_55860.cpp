// Engine unit .text 0x80055860..0x800558A8: compares a counted byte run of
// two buffers at the object's +8 offset (1 function).
#include "ig/ig_object.h"

extern "C" igS32 fn_80055860(void* self, const igU8* a, const igU8* b) {
    igS32 offset = *(igS32*)((char*)self + 8);
    const igU8* pa = a + offset;
    const igU8* pb = b + offset;
    igS32 count = *(igU16*)((char*)self + 0x14);
    for (igS32 i = 0; i < count; i++) {
        if (pa[i] != pb[i])
            return 0;
    }
    return 1;
}
