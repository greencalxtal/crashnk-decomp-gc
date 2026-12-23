// Engine unit .text 0x80150994..0x80150A6C (1 function): factory of one 0x10-byte
// engine object. Allocates it, runs igObject's ctor, releases its one reference
// and frees it; returns the engine context slot at +0x390 read through it.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_802207C8[];
extern char lbl_80221068[];
void __ct__8igObjectFv(void* p);
void __dl__8igObjectFPv(void* p);
}

static inline void relRef(void* p) {
    if (p)
        ((igObject*)p)->release();
}

struct Obj10 {
    void* _00;  // vptr
    igU32 _04;  // igObject refcount
    void* _08;  // igRef
    igU32 _0C;
};

extern "C" void* fn_80150994() {
    Obj10* o = (Obj10*)igObject::operator new(0x10, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->_00 = lbl_802207C8;
        o->_08 = 0;
        o->_00 = lbl_80221068;
    }
    void* v = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->_00 = lbl_80221068;
        o->_00 = lbl_802207C8;
        relRef(o->_08);
        __dl__8igObjectFPv(o);
    }
    return v;
}
