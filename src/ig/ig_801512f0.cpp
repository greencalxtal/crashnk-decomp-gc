// Engine unit .text 0x801512F0..0x801514D8 (1 function): factory of one 0x3C-byte
// engine object. Allocates it, runs igObject's ctor, releases its refs and frees
// it; returns the engine context slot at +0x390 read through the object.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_80220E40[];
extern char lbl_8021EAD0[];
extern char lbl_8021F010[];
extern char lbl_802214D0[];
void __ct__8igObjectFv(void* p);
void __dl__8igObjectFPv(void* p);
}

static inline void relRef(void* p) {
    if (p)
        ((igObject*)p)->release();
}

struct Obj3C {
    void* _00;  // vptr
    igU32 _04;  // igObject refcount
    void* _08;  // igRef
    igU8 _0C[0x18];
    void* _24;  // igRef
    void* _28;  // igRef
    void* _2C;  // igRef
    void* _30;  // igRef
};

extern "C" void* fn_801512F0() {
    Obj3C* o = (Obj3C*)igObject::operator new(0x3C, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->_00 = lbl_80220E40;
        o->_08 = 0;
        o->_00 = lbl_8021EAD0;
        o->_00 = lbl_8021F010;
        o->_24 = 0;
        o->_00 = lbl_802214D0;
        o->_28 = 0;
        o->_2C = 0;
        o->_30 = 0;
    }
    void* v = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->_00 = lbl_802214D0;
        relRef(o->_30);
        relRef(o->_2C);
        relRef(o->_28);
        o->_00 = lbl_8021F010;
        relRef(o->_24);
        o->_00 = lbl_8021EAD0;
        o->_00 = lbl_80220E40;
        relRef(o->_08);
        __dl__8igObjectFPv(o);
    }
    return v;
}
