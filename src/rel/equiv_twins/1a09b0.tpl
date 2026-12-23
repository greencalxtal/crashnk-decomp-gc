//@ group: fn_1_1A09B0
//@ reference: fn_1_1A09B0
// 284 B, 2 copies. Append-if-absent on an 8-byte element array: null item and
// full-array checks (signed compare), a per-element vtable +8 call with
// (self, item, element), an early reject on a nonzero result, else the item's
// two words are copied at the end and the count is incremented. The boolean
// is held by pointer on the stack in retail; here a plain local. No symbol
// references.
#include "rel/twins.h"

struct Eq1A09B0Self;

struct Eq1A09B0Vt {
    virtual int test(Eq1A09B0Self* self, void* item, u8* elem);   // +0x08
};

struct Eq1A09B0Self {
    int f0;             // 0x00
    u8* f4;             // 0x04
    Eq1A09B0Vt* f8;     // 0x08
    u8 padC[4];
    int f10;            // 0x10
};

struct Eq1A09B0Item {
    u32 f0;             // 0x00
    u32 f4;             // 0x04
};

extern "C" int ${name}(Eq1A09B0Self* self, Eq1A09B0Item* item) {
    if (item == 0) {
        return 0;
    }
    if (self->f0 <= self->f10) {
        return 0;
    }
    int found = 1;
    int i = 0;
    int off = 0;
    while (i < self->f10) {
        int (*test)(Eq1A09B0Self*, Eq1A09B0Item*, u8*) =
            (int (*)(Eq1A09B0Self*, Eq1A09B0Item*, u8*))((void**)self->f8)[2];
        if (test(self, item, (u8*)self->f4 + off)) {
            found = 0;
            break;
        }
        i++;
        off += 8;
    }
    if (found == 0) {
        return 0;
    }
    u8* dst = (u8*)self->f4 + self->f10 * 8;
    *(u32*)dst = item->f0;
    *(u32*)(dst + 4) = item->f4;
    self->f10++;
    return 1;
}
