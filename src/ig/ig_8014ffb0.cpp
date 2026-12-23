// Engine unit .text 0x8014FFB0..0x80150134 (3 functions): a reference slot
// setter (fn_8014FFB0) and two small virtual-call helpers (fn_80150068,
// fn_801500FC). The slot is the object's _08 reference, _0C its flag word.
#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

static inline void relRef(void* p) {
    if (p)
        ((igObject*)p)->release();
}

struct Holder {
    void* _00;  // vptr
    igU32 _04;  // refcount
    void* _08;  // igRef
    igU32 _0C;  // flag bits
};

extern "C" void fn_8014FFB0(void* self, void* value) {
    Holder* h = (Holder*)self;
    if (h->_08 != value) {
        if (h->_08)
            ((void (*)(void*))VT(h)[0x54 / 4])(h);
        if (value)
            ((igObject*)value)->addRef();
        relRef(h->_08);
        h->_08 = value;
        if (h->_08)
            ((void (*)(void*))VT(h)[0x50 / 4])(h);
    }
}

extern "C" void fn_80150068(void* self) {
    Holder* h = (Holder*)self;
    void* x = h->_08;
    ((void (*)(void*))VT(x)[0x2CC / 4])(x);
    h->_0C = 3;
    void* m = h->_08;
    igS32 n = ((igS32(*)(void*))VT(m)[0xBC / 4])(m);
    igS32 r = ((igS32(*)(void*, igS32))VT(m)[0xD8 / 4])(m, n);
    if (r > 0)
        h->_0C |= 4;
}

extern "C" void fn_801500FC(void* self) {
    Holder* h = (Holder*)self;
    void* x = h->_08;
    ((void (*)(void*, igU32))VT(x)[0x2B0 / 4])(x, h->_0C);
}
