// Engine unit .text 0x80054EF8..0x80055178: memory-pool block sizing, copy
// helpers and a per-index dispatch of a pool object.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* memcpy(void* dst, const void* src, igSize n);

struct PoolObj {
    igU8  _00[8];
    igU32 _08;   // base offset added to every block request
    igU8  _0C[8];
    igU16 _14;   // element size
    igU8  _16[0xF];
    igU8  _25;
    igU8  _26;
};

extern "C" igS32 fn_80054EF8(void* self, igS32 offset) {
    PoolObj* o = (PoolObj*)self;
    if (o->_26 == 0) {
        return 0;
    }
    return ((igS32)((igObjectVt*)self)->v0x0BC((void*)(offset + o->_08)) + 3) & ~3;
}

extern "C" igS32 fn_80054F48(void* self, igS32 offset, igS32 size) {
    PoolObj* o = (PoolObj*)self;
    return ((igS32)((igObjectVt2*)self)->v0x0C0((void*)(offset + o->_08), (void*)(size + 4)) + 7) & ~3;
}

extern "C" igS32 fn_80054F88(void* self, igS32 offset) {
    PoolObj* o = (PoolObj*)self;
    return ((igS32)((igObjectVt*)self)->v0x0C0((void*)(offset + o->_08)) + 3) & ~3;
}

extern "C" igS32 fn_80054FC4(void* self, void* dst, const void* src, igS32 unused, igU8 flag) {
    PoolObj* o = (PoolObj*)self;
    memcpy(dst, src, o->_14);
    if (flag)
        ((igObjectVt2*)self)->v0x0C4(dst, (void*)1);
    return o->_14;
}

extern "C" igS32 fn_80055034(void* self, const void* src, void* dst, igS32 unused, igU8 flag) {
    PoolObj* o = (PoolObj*)self;
    memcpy(dst, src, o->_14);
    if (flag)
        ((igObjectVt2*)self)->v0x0C4(dst, (void*)1);
    return o->_14;
}

extern "C" igS32 fn_800550A0(void* self) {
    PoolObj* o = (PoolObj*)self;
    if (!o->_26 || o->_25)
        return 0;
    return (o->_14 + 3) & ~3;
}

extern "C" void fn_800550D0(void* self, igS32 a, igS32 b, igS32 index) {
    switch (index) {
    case 0:
        ((igObjectVt0*)self)->v0x084();
        break;
    case 1:
        ((igObjectVt0*)self)->v0x088();
        break;
    case 2:
        ((igObjectVt0*)self)->v0x08C();
        break;
    case 3:
        ((igObjectVt0*)self)->v0x090();
        break;
    case 4:
        ((igObjectVt0*)self)->v0x094();
        break;
    }
}
