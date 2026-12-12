// Engine unit .text 0x80088F74..0x80089098: copies two fields into a helper
// call and forwards a cached object's field through its vtable, then a pair of
// vtable forwards with lazy object creation (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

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
        ((void (*)(void*))VT(lbl_802392F8)[0x6C / 4])(lbl_802392F8);
    }
}

extern "C" void fn_80088FD8(void* self, void* arg) {
    ((FnSet)VT(self)[0x74 / 4])(self, ((FnGet)VT(arg)[0x25C / 4])(arg));
    ((FnSet)VT(self)[0x78 / 4])(self, ((FnGet)VT(arg)[0x264 / 4])(arg));
    if (!lbl_802392F8)
        lbl_802392F8 = (igObject*)((void* (*)(void*, void*))VT(arg)[0x5C / 4])(arg, lbl_801FF108);
}
