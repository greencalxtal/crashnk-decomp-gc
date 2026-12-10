// Engine unit .text 0x800687C8..0x80068940: factory of one engine object
// (1 function). Allocates 0x2C bytes, constructs it, reads the engine context
// slot at +0x390 through it, releases its four stored objects and frees it;
// returns the slot value.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

// Unknown class; layout read from the retail code.
struct Obj : igObject {
    igRef<igObject> _08;   // 0x08
    igRef<igObject> _0C;   // 0x0C
    igRef<igObject> _10;   // 0x10
    igRef<igObject> _14;   // 0x14
};

extern "C" igS32 fn_800687C8() {
    void* p = igObject::operator new(0x2C, (igMemoryPool*)0);
    Obj* o = p ? ::new (p) Obj() : 0;
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o)
        delete o;
    return v;
}
