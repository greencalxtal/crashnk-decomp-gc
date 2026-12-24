// fn_801405BC sets a once-flag; fn_80140600/fn_80140644 invoke a stored member function.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern signed char lbl_80242599;
extern igU8 lbl_80242598;
}

class Target {};

struct Callback {
    igU8 _00[8];
    Target* object;                  // 0x08
    union {
        void* (Target::*call)();     // 0x0C
        void* (Target::*call1)(igU32);
    };
    igU32 arg;                       // 0x18
};

extern "C" void fn_801405BC() {
    if (!lbl_80242599) {
        lbl_80242599 = 1;
        lbl_80242598 = 0;
    }
    if (!lbl_80242598)
        lbl_80242598 = 1;
}

extern "C" void* fn_80140600(Callback* self) {
    void* (Target::*call)() = self->call;
    return (self->object->*call)();
}

extern "C" void* fn_80140644(Callback* self) {
    void* (Target::*call)(igU32) = self->call1;
    return (self->object->*call)(self->arg);
}
