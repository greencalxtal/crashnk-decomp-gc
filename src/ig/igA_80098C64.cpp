// Engine unit .text 0x80098C64..0x80098E30: factory of a 0x68-byte igObject
// subclass with four reference fields (0xC, 0x30, 0x38, 0x40) and a six-slot
// container at 0x48; it installs three vtable bases, initialises and destroys
// the container with fn_80007024/fn_80006FAC, reads the default-value slot,
// releases the fields and deletes the object (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void __ct__8igObjectFv(void*);
extern void* lbl_801FE974;
extern void* lbl_801FEB08;
extern void* lbl_802030F8;
extern void* lbl_80203738;
void fn_80007024(void*, void*, void*, int, int);
void fn_80006FAC(void*, void*, int, int);
void fn_8008B5A4();
void fn_80098E30();
}

class Sub : public igObject {
public:
    void* f08;    // 0x08
    igObject* f0C; // 0x0C
    igU8 _10[0x20];
    igObject* f30; // 0x30
    igU8 _34[4];
    igObject* f38; // 0x38
    igU8 _3C[4];
    igObject* f40; // 0x40
    igU8 _44[0x04];
    igU8 f48[0x20]; // 0x48: container
};

extern "C" igS32 fn_80098C64() {
    Sub* o = (Sub*)igObject::operator new(0x68, 0);
    if (o) {
        __ct__8igObjectFv(o);
        *(void**)o = &lbl_801FEB08;
        *(void**)o = &lbl_801FE974;
        *(void**)o = &lbl_802030F8;
        o->f0C = 0;
        o->f30 = 0;
        o->f38 = 0;
        o->f40 = 0;
        *(void**)o = &lbl_80203738;
        fn_80007024(o->f48, (void*)fn_80098E30, (void*)fn_8008B5A4, 4, 6);
    }
    igS32 value = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = &lbl_80203738;
        fn_80006FAC(o->f48, (void*)fn_8008B5A4, 4, 6);
        if (o) {
            *(void**)o = &lbl_802030F8;
            if (o->f40)
                o->f40->release();
            if (o->f38)
                o->f38->release();
            if (o->f30)
                o->f30->release();
            if (o->f0C)
                o->f0C->release();
        }
        igObject::operator delete(o);
    }
    return value;
}
