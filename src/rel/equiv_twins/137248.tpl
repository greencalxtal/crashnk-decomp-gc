//@ group: fn_1_137248
//@ reference: fn_1_137248
// 140 B, 2 copies. Flagged teardown: bit 5 of the byte at +0x18 and a live
// +0xC member decide a vtable +0x18 call with 1, then the destructor slot +8
// with -1, then the +8 member's vtable +0x2C slot with self as argument.
#include "rel/twins.h"

typedef void (*Eq137248Fn)(void*, void*);

struct Eq137248Obj {
    Eq137248Fn* vt;   // 0x00
    void* f4;         // 0x04
    void* f8;         // 0x08
    void* fC;         // 0x0C
    char pad[8];      // 0x10
    u8 f18;           // 0x18
};

extern "C" void ${name}(Eq137248Obj* self) {
    if ((self->f18 & 0x20) != 0 && self->fC != 0) {
        self->vt[6](self, (void*)1);
    }
    self->vt[2](self, (void*)-1);
    void* other = self->f8;
    if (other != 0) {
        ((Eq137248Fn*)*(void**)other)[11](other, self);
    }
}
