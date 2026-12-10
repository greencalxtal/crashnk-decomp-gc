// Engine unit .text 0x800982C4..0x80098398: factory of a 0x14-byte igObject
// subclass. It allocates the object, constructs the base, installs three
// successive vtables, clears the reference at 0xC, reads the default-value
// slot, releases the reference and deletes the object (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void __ct__8igObjectFv(void*);
extern void* lbl_801FE974;
extern void* lbl_801FEB08;
extern void* lbl_80203488;
}

class Sub : public igObject {
public:
    void* f08;    // 0x08
    igObject* f0C; // 0x0C
    igU32 f10;    // 0x10
};

extern "C" igS32 fn_800982C4() {
    Sub* o = (Sub*)igObject::operator new(0x14, 0);
    if (o) {
        __ct__8igObjectFv(o);
        *(void**)o = &lbl_801FEB08;
        *(void**)o = &lbl_801FE974;
        *(void**)o = &lbl_80203488;
        o->f0C = 0;
    }
    igS32 value = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = &lbl_80203488;
        if (o->f0C)
            o->f0C->release();
        igObject::operator delete(o);
    }
    return value;
}
