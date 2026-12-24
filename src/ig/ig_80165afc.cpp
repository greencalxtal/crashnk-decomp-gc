// Engine unit .text 0x80165AFC..0x80165C8C (1 function): factory of one 0x1C-byte
// engine object. Allocates it, runs igObject's ctor, releases its four refs and
// frees it; returns the engine context slot at +0x390 read through the object.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F2EFC[];
extern char lbl_802244BC[];
extern char lbl_8022446C[];
void __ct__8igObjectFv(void* p);
void __dl__8igObjectFPv(void* p);
}

static inline void relRef(void* p) {
    if (p)
        ((igObject*)p)->release();
}

struct Obj1C {
    void* _00;  // vptr
    igU32 _04;  // igObject refcount
    void* _08;  // igRef
    void* _0C;  // igRef
    void* _10;  // igRef
    void* _14;  // igRef
};

extern "C" void* fn_80165AFC() {
    Obj1C* o = (Obj1C*)igObject::operator new(0x1C, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->_00 = lbl_801F2EFC;
        o->_08 = 0;
        o->_0C = 0;
        o->_10 = 0;
        o->_14 = 0;
        o->_00 = lbl_802244BC;
        o->_00 = lbl_8022446C;
    }
    void* v = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->_00 = lbl_8022446C;
        o->_00 = lbl_802244BC;
        o->_00 = lbl_801F2EFC;
        relRef(o->_14);
        relRef(o->_10);
        relRef(o->_0C);
        relRef(o->_08);
        __dl__8igObjectFPv(o);
    }
    return v;
}
