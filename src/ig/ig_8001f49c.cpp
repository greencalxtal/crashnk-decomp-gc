// ig unit .text 0x8001F49C-0x8001F558
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

// Unknown class; layout read from the retail code.
struct Obj {
    void* vt;         // 0
    igU32 refCount;   // 4
    igU8 _08[4];
    igStringRef _0C;  // 0x0C reference-counted string
    igU8 _10[0x24];
};

extern "C" Obj* fn_8001F3A8(void*);

extern "C" char lbl_801F0F54[];
extern "C" char lbl_801F9E10[];

// Returns the class default-value slot, read through a temporary instance.
extern "C" igS32 fn_8001F49C() {
    Obj* o = (Obj*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (o)
        o = fn_8001F3A8(o);
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        // destructor chain: the class vtables are restored before the release
        o->vt = lbl_801F0F54;
        o->vt = lbl_801F9E10;
        o->_0C.~igStringRef();
        igObject::operator delete(o);
    }
    return v;
}
