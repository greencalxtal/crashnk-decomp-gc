// Engine unit .text 0x80058FD8..0x80059028: igObject allocation operator.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* lbl_802334E4;

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool) {
    void* block = ((igObjectVt*)lbl_802334E4)->v0x0B4((void*)(size + (igU32)pool));
    return (char*)block + (igU32)pool;
}
