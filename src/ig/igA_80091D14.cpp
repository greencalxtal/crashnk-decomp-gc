// Engine unit .text 0x80091D14..0x80091E28: sub-object callbacks and a byte
// setter (4 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct Sub {
    void** vtable;  // 0x00
    igU8 _04[0x0C];
    igS32 w10;      // 0x10
};

struct Host {
    void** vtable;  // 0x00
    igU8 _04[0x0C];
    Sub* p10;       // 0x10
    igU8 b14;       // 0x14
};

typedef void (*Fn54)(Sub*);
typedef void (*Fn68)(Sub*);
typedef igS32 (*Fn130)(void*, igS32);
typedef void (*Fn74)(Host*, igS32);

extern "C" void fn_800E1A14(igS32 a, igS32 b, igU8 c);

extern "C" void fn_80091D14(Host* self, igS32 arg) {
    Sub* sub = self->p10;
    if (sub != 0) {
        if (sub->w10 == -1)
            ((Fn54)sub->vtable[0x54 / 4])(sub);
        fn_800E1A14(arg, sub->w10, self->b14);
    }
}

extern "C" void fn_80091D84(Host* self, void* arg) {
    Sub* sub = self->p10;
    if (sub != 0) {
        igS32 value = ((Fn130)(*(void***)arg)[0x130 / 4])(arg, sub->w10);
        ((Fn74)self->vtable[0x74 / 4])(self, value);
    }
}

extern "C" void fn_80091DE8(Host* self, igU8 value) {
    self->b14 = value;
}

extern "C" void fn_80091DF0(Host* self) {
    Sub* sub = self->p10;
    if (sub != 0)
        ((igObjectVt0*)sub)->v0x068();
}
