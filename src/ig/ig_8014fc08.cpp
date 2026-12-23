// Engine unit .text 0x8014FC08..0x8014FD4C (1 function): factory of one 0x30-byte
// engine object. Allocates it, runs igObject's ctor, sets the vptrs, releases
// its three references and frees it; returns the engine context slot at +0x390
// read through the object (read before the null test, as retail does).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_80220DE8[];
extern char lbl_80220F80[];
void __ct__8igObjectFv(void* p);
void __dl__8igObjectFPv(void* p);
}

static inline void relRef(void* p) {
    if (p)
        ((igObject*)p)->release();
}

struct Obj30 {
    void* _00;  // vptr
    igU32 _04;  // igObject refcount
    void* _08;  // igRef
    igU8 _0C[0x1C];
    void* _28;  // igRef
    void* _2C;  // igRef
};

extern "C" void* fn_8014FC08() {
    Obj30* o = (Obj30*)igObject::operator new(0x30, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->_00 = lbl_80220DE8;
        o->_08 = 0;
        o->_28 = 0;
        o->_00 = lbl_80220F80;
        o->_2C = 0;
    }
    void* v = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->_00 = lbl_80220F80;
        relRef(o->_2C);
        o->_00 = lbl_80220DE8;
        relRef(o->_28);
        relRef(o->_08);
        __dl__8igObjectFPv(o);
    }
    return v;
}
