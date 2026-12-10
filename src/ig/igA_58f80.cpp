// Engine unit .text 0x80058F80..0x80058FD8: allocates a block from a pool
// (default pool when none is given) and returns the data pointer past the
// leading header.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* lbl_802334E4;

extern "C" void* fn_80058F80(igS32 offset, igS32 size, void* pool) {
    if (!pool)
        pool = lbl_802334E4;
    void* block = ((igObjectVt*)pool)->v0x0B4((void*)(offset + size));
    return (char*)block + size;
}
