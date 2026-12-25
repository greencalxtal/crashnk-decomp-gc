// Engine unit .text 0x80066AD0..0x80066B8C: factory for one engine object
// (1 function). Allocates 0x34 bytes, runs the class constructor, reads the
// engine context slot at +0x390 through the new object, releases its string
// member and frees it; returns the slot value.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

// Unknown class; layout read from the retail code.
struct Obj {
    void* vt;         // 0
    igU32 refCount;   // 4
    igU8 _08[4];
    igStringRef _0C;  // 0x0C reference-counted string
    igU8 _10[0x24];
};

extern "C" Obj* fn_800669DC(void*);

extern "C" char lbl_801FBF1C[];
extern "C" char lbl_801F9E10[];

extern "C" igS32 fn_80066AD0() {
    Obj* o = (Obj*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (o)
        o = fn_800669DC(o);
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        // destructor chain: the class vtables are restored before the release
        o->vt = lbl_801FBF1C;
        o->vt = lbl_801F9E10;
        o->_0C.~igStringRef();
        igObject::operator delete(o);
    }
    return v;
}
