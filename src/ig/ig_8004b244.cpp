// ig unit .text 0x8004B244-0x8004B2C0
// Engine unit: aligned realloc through the block's owning pool.
#include "ig/ig_types.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void* fn_8004B15C(igU32 size, igU32 align);
void* fn_8004E358(void* ptr);
}

extern "C" void* fn_8004B244(void* ptr, igS32 bytes, igS32 align) {
    if (!ptr)
        return fn_8004B15C(bytes, align);
    void* pool = fn_8004E358(ptr);
    if (pool)
        return ((void* (*)(void*, void*, igS32, igS32))VFN(pool, 0xC8))(pool, ptr, bytes, align);
    return 0;
}
