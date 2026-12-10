// Engine unit .text 0x80068F08..0x80068FEC: factory of one engine object
// (1 function). Allocates 0x40 bytes, runs the class constructor, reads the
// engine context slot at +0x390 through it, releases its string member and
// frees it; returns the slot value.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

// Unknown class; layout read from the retail code.
struct Obj : igObject {
    igU8 _08[4];
    igStringRef _0C;   // 0x0C reference-counted string
    igU8 _10[0x30];
};

extern "C" void fn_8006A00C(void* self);

extern "C" igS32 fn_80068F08() {
    Obj* o = (Obj*)igObject::operator new(0x40, (igMemoryPool*)0);
    if (o)
        fn_8006A00C(o);
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->_0C.~igStringRef();
        igObject::operator delete(o);
    }
    return v;
}
