// Engine unit .text 0x80099EB8..0x80099FE4: factory of a 0x18-byte
// igNamedObject. It allocates the object, constructs the base, installs three
// successive vtables, clears the 0x8 string reference and the 0x14 reference,
// reads the default-value slot, then destroys both references and deletes the
// object (1 function, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void __ct__8igObjectFv(void*);
extern void* __vt__13igNamedObject;
extern void* lbl_801F7788;
extern void* lbl_80203AF4;
}

class Sub : public igObject {
public:
    igStringRef f08; // 0x08
    igU8 _0C[0x08];
    igObject* f14;   // 0x14
};

extern "C" igS32 fn_80099EB8() {
    Sub* o = (Sub*)igObject::operator new(0x18, 0);
    if (o) {
        __ct__8igObjectFv(o);
        *(void**)o = &__vt__13igNamedObject;
        *(void**)o = &lbl_801F7788;
        o->f08._p = 0;
        *(void**)o = &lbl_80203AF4;
        o->f14 = 0;
    }
    igS32 value = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = &lbl_80203AF4;
        if (o->f14)
            o->f14->release();
        if (o) {
            *(void**)o = &lbl_801F7788;
            if (o) {
                *(void**)o = &__vt__13igNamedObject;
                o->f08.~igStringRef();
            }
        }
        igObject::operator delete(o);
    }
    return value;
}
