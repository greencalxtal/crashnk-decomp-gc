// Engine unit .text 0x8008BDE0..0x8008BFD0: two functions that drive an
// object's vtable state machine around a second object (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

typedef igS32 (*FnSi)(void*);
typedef void (*FnV)(void*);
typedef void (*FnVi)(void*, igS32);
typedef void (*FnVp)(void*, void*);
typedef void* (*FnP)(void*);
typedef igS32 (*FnSiiii)(void*, igS32, igS32, igS32);
typedef void (*FnVpi)(void*, void*, igS32);

#define VT(obj) (*(void***)(obj))

extern "C" void fn_8008BDE0(void* a, void* b) {
    if (((FnSi)VT(a)[0x88 / 4])(a) == -1) {
        ((FnV)VT(a)[0x80 / 4])(a);
        igS32 x = ((FnSi)VT(a)[0x7C / 4])(a);
        igS32 y = ((FnSi)VT(a)[0x78 / 4])(a);
        igS32 r = ((FnSiiii)VT(b)[0x418 / 4])(b, ((FnSi)VT(a)[0x74 / 4])(a), y, x);
        if (r != -1) {
            ((FnVp)VT(a)[0x94 / 4])(a, b);
            ((FnVi)VT(a)[0x8C / 4])(a, r);
            return;
        }
        ((FnV)VT(a)[0x84 / 4])(a);
    }
}

extern "C" void fn_8008BEF8(void* a) {
    union {
        igU8 b[0x18];
        igF64 align;
    } tmp;
    if (((FnSi)VT(a)[0x88 / 4])(a) != -1) {
        igS32 old = ((FnSi)VT(a)[0x88 / 4])(a);
        ((FnVi)VT(a)[0x8C / 4])(a, -1);
        void* o = ((FnP)VT(a)[0x90 / 4])(a);
        ((FnVpi)VT(o)[0x420 / 4])(&tmp, o, old);
        ((FnV)VT(a)[0x84 / 4])(a);
        ((FnVi)VT(a)[0x94 / 4])(a, 0);
    }
}
