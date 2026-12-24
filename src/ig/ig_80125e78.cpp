// ig unit .text 0x80125E78-0x80125EC0 (fn_80125E78): setter of the word at +0x14 that
// notifies the object (virtual at 0x5C) when it drops to zero.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

struct Counter : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    igU8 _08[0x14 - 0x08];
    igS32 value;  // +0x14
};

extern "C" void fn_80125E78(Counter* self, igS32 value) {
    if (value != self->value) {
        self->value = value;
        if (self->value == 0)
            self->v5C();
    }
}
