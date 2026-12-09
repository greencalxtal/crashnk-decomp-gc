// Engine unit .text 0x8005CD10..0x8005CD98: serialise every element of a
// container and round the byte count up to a word (1 function).
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80060F98(void* self, void* a, igS32 offset, void* c, void* d);
}

extern "C" igS32 fn_8005CD10(void* self, void* a, igS32 offset, void* c, void* d) {
    igS32 start = offset;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        offset += fn_80060F98(self, a, offset, c, d);
        a = (char*)a + 4;
    }
    return (offset - start + 3) & ~3;
}
