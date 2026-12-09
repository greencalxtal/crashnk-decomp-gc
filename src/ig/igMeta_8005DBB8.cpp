// Engine unit .text 0x8005DBB8..0x8005DC0C: compares two array elements.
#include "ig/ig_types.h"

extern "C" igS32 fn_8005A1C0(void*, void*);

extern "C" igS32 fn_8005DBB8(void* self, void* a, void* b) {
    igS32 off = *(igS32*)((char*)self + 8);
    void* pa = *(void**)((char*)a + off);
    void* pb = *(void**)((char*)b + off);
    if (pa == pb)
        return 1;
    if (!pa || !pb)
        return 0;
    return fn_8005A1C0(pa, pb);
}
