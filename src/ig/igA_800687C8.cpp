// Engine unit .text 0x800687C8..0x80068940: factory of one engine object
// (1 function). Allocates 0x2C bytes, constructs it, reads the engine context
// slot at +0x390 through it, releases its four stored objects and frees it;
// returns the slot value.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FB140[];
extern char lbl_801FC290[];
void __ct__8igObjectFv(void* p);
void __dl__8igObjectFPv(void* p);
}

// The 0x2C-byte object: igObject's vptr and refcount, then four igRefs. Kept
// non-polymorphic so the unit does not emit a vtable that would reference the
// (never defined) igObject virtual slots.
struct Obj {
    void* _00;  // 0x00 vptr
    igU32 _04;  // 0x04 refcount
    igRef<igObject> _08;
    igRef<igObject> _0C;
    igRef<igObject> _10;
    igRef<igObject> _14;
};

extern "C" igS32 fn_800687C8() {
    Obj* o = (Obj*)igObject::operator new(0x2C, (igMemoryPool*)0);
    if (o) {
        ::new (o) Obj();
        __ct__8igObjectFv(o);
        o->_00 = lbl_801FC290;
    }
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->~Obj();
        __dl__8igObjectFPv(o);
    }
    return v;
}
