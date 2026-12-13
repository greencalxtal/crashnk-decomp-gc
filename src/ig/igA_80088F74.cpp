// Engine unit .text 0x80088F74..0x80089098: copies two fields into a helper
// call and forwards a cached object's field through its vtable, then a pair of
// vtable forwards with lazy object creation (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igObject* lbl_802392F8;
extern char lbl_801FF108[];
void fn_800E4130(void* arg, igU32 a, igU32 b);
}

struct Owner {
    igU8 _00[0x0C];
    igU32 w0C;      // 0x0C
    igU32 w10;      // 0x10
    igU32 w14;      // 0x14
};

typedef void* (*FnGet)(void*);
typedef void (*FnSet)(void*, void*);

extern "C" void fn_80088F74(Owner* self, void* arg) {
    fn_800E4130(arg, self->w0C, self->w10);
    if (lbl_802392F8) {
        *(igU32*)((char*)lbl_802392F8 + 0x14) = self->w14;
        ((igObjectVt0*)lbl_802392F8)->v0x06C();
    }
}

extern "C" void fn_80088FD8(void* self, void* arg) {
    ((igObjectVtBig*)self)->v0x074(((igObjectVtBig0*)arg)->v0x25C());
    ((igObjectVtBig*)self)->v0x078(((igObjectVtBig0*)arg)->v0x264());
    if (!lbl_802392F8)
        lbl_802392F8 = (igObject*)((igObjectVt*)arg)->v0x05C(lbl_801FF108);
}
