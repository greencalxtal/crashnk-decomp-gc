// Engine unit .text 0x8005C704..0x8005C784: serialises every element of a
// container through fn_8005D5B8 and returns the bytes used (1 function).
#include "ig/ig_object.h"

extern "C" {
igS32 fn_8005D5B8(void* self, void* a, igS32 offset, void* c, void* d);
}

extern "C" igS32 fn_8005C704(void* self, void* a, igS32 offset, void* c, void* d) {
    igS32 start = offset;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        offset += fn_8005D5B8(self, a, offset, c, d);
        a = (char*)a + 4;
    }
    return offset - start;
}
