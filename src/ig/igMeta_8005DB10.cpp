// Engine unit .text 0x8005DB10..0x8005DB64: compares two array elements.
#include "ig/ig_types.h"

extern "C" igS32 fn_8005A2B4(void*, void*);

extern "C" igS32 fn_8005DB10(void* self, void* a, void* b) {
    igS32 off = *(igS32*)((char*)self + 8);
    void* pa = *(void**)((char*)a + off);
    void* pb = *(void**)((char*)b + off);
    if (pa == pb)
        return 1;
    if (!pa || !pb)
        return 0;
    return fn_8005A2B4(pa, pb);
}
