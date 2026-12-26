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

// Field vtable: slot 0x0BC writes the value to the stream, 0x0C0 reads it back.
// Retail forwards stream, file and flag in r5..r7 untouched.
#define FILL5(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4();
class FieldVt {
public:
    IG_MWCC_VT_HEADER();
    FILL5(a) FILL5(b) FILL5(c) FILL5(d) FILL5(e) FILL5(f) FILL5(g) FILL5(h) FILL5(i) // 0x008..0x0B8
    virtual igS32 write(void* value, void* stream, void* file, igU8 flag);           // 0x0BC
    virtual igS32 read(void* value, void* stream, void* file, igU8 flag);            // 0x0C0
};

extern "C" igS32 fn_80054EF8(void* self, igS32 offset, void* stream, void* file, igU8 flag) {
    PoolObj* o = (PoolObj*)self;
    if (o->_26 == 0) {
        return 0;
    }
    return (((FieldVt*)self)->write((void*)(offset + o->_08), stream, file, flag) + 3) & ~3;
}

extern "C" igS32 fn_80054F48(void* self, igS32 offset, igS32 stream, void* file, igU8 flag) {
    PoolObj* o = (PoolObj*)self;
    return (((FieldVt*)self)->read((void*)(offset + o->_08), (void*)(stream + 4), file, flag) + 7) & ~3;
}

extern "C" igS32 fn_80054F88(void* self, igS32 offset, void* stream, void* file, igU8 flag) {
    PoolObj* o = (PoolObj*)self;
    return (((FieldVt*)self)->read((void*)(offset + o->_08), stream, file, flag) + 3) & ~3;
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

extern "C" void fn_800550D0(void* self, void* a, void* b, igS32 index) {
    switch (index) {
    case 0:
        ((igObjectVt2*)self)->v0x084(a, b);
        break;
    case 1:
        ((igObjectVt2*)self)->v0x088(a, b);
        break;
    case 2:
        ((igObjectVt2*)self)->v0x08C(a, b);
        break;
    case 3:
        ((igObjectVt2*)self)->v0x090(a, b);
        break;
    case 4:
        ((igObjectVt2*)self)->v0x094(a, b);
        break;
    }
}
