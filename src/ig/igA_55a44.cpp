// Engine unit .text 0x80055A44..0x80055B1C: memcpy into a pool block at a
// base offset, in-place row reversal, and the block flush hook.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* memcpy(void* dst, const void* src, igSize n);

struct PoolObj {
    igU8  _00[8];
    igU32 _08;   // base offset added to every block request
    igU8  _0C[8];
    igU16 _14;   // element size
};

extern "C" void fn_80055A44(void* self, igS32 offset, const void* src) {
    PoolObj* o = (PoolObj*)self;
    memcpy((void*)(offset + o->_08), src, o->_14);
}

