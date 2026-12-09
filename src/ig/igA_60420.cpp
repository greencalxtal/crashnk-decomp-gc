// Engine unit .text 0x80060420..0x80060528: serialise every element of a
// container into a buffer (2 functions). The first returns the bytes used,
// the second the same total rounded up to a word.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80060ED8(void* self, void* a, igS32 offset, void* c, void* d);
igS32 fn_80060F98(void* self, void* a, igS32 offset, void* c, void* d);
}

extern "C" igS32 fn_80060420(void* self, void* a, igS32 offset, void* c, void* d) {
    igS32 start = offset;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x38); i++) {
        offset += fn_80060ED8(self, a, offset, c, d);
        a = (char*)a + 4;
    }
    return offset - start;
}

extern "C" igS32 fn_800604A0(void* self, void* a, igS32 offset, void* c, void* d) {
    igS32 start = offset;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x38); i++) {
        offset += fn_80060F98(self, a, offset, c, d);
        a = (char*)a + 4;
    }
    return (offset - start + 3) & ~3;
}
