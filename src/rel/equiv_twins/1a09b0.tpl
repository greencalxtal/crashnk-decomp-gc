//@ group: fn_1_1A09B0
//@ reference: fn_1_1A09B0
// 284 B, 2 copies. Append-if-absent on an 8-byte element array: null item and
// full-array checks (signed compare), a per-element vtable +8 call with
// (self, item, element), an early reject on a nonzero result, else the item's
// two words are copied at the end and the count is incremented. The boolean
// is held by pointer on the stack in retail; here a plain local. No symbol
// references.
#include "rel/twins.h"

struct Eq1A09B0Self {
    int f0;             // 0x00
    u8* f4;             // 0x04
    // The vtable pointer sits here, at 0x08; the test is the first virtual.
    virtual u8 test(void* item, u8* elem);
    u8 padC[4];
    int f10;            // 0x10
};

struct Eq1A09B0Item {
    u32 f0;             // 0x00
    u32 f4;             // 0x04
};

// Retail keeps the search state in a stack record (an inlined visitor).
struct Eq1A09B0Find {
    u8* found;
    Eq1A09B0Item* item;
    Eq1A09B0Self* self;
};

static inline int eq1a09b0_visit(Eq1A09B0Find* find, u8* elem) {
    if (find->self->test(find->item, elem)) {
        *find->found = 0;
        return 1;
    }
    return 0;
}

extern "C" int ${name}(Eq1A09B0Self* self, Eq1A09B0Item* item) {
    if (item == 0) {
        return 0;
    }
    if (self->f0 > self->f10) {
        u8 found = 1;
        Eq1A09B0Find find;
        find.found = &found;
        find.item = item;
        find.self = self;
        int off = 0;
        for (int i = 0; i < self->f10; i++, off += 8) {
            if (eq1a09b0_visit(&find, (u8*)self->f4 + off) == 1) {
                break;
            }
        }
        if (found == 0) {
            return 0;
        }
        u8* dst = (u8*)self->f4 + self->f10 * 8;
        *(u32*)dst = item->f0;
        *(u32*)(dst + 4) = item->f4;
        self->f10++;
    } else {
        return 0;
    }
    return 1;
}
