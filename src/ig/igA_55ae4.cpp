// Engine unit .text 0x80055AE4..0x80055B1C: flushes a pool block at a base
// offset through the object hook.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct PoolObj {
    igU8  _00[8];
    igU32 _08;
};

extern "C" void fn_80055AE4(void* self, igS32 offset) {
    PoolObj* o = (PoolObj*)self;
    void* block = (void*)(offset + o->_08);
    ((igObjectVt2*)self)->v0x0C4(block, (void*)1);
}
