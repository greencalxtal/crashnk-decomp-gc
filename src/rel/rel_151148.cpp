// REL unit .text 0x151148..0x15127C: resets the accumulator words at
// self->8->8 (+0x54..+0x64), walks the 0x10-byte entry table at +0x50
// (stopping at the first entry whose first word is zero), calling the
// inner object's vtable +0x80 method on each live entry and either the
// +0x30 method with self->8->8->0x68 (accumulating that word, and the
// product of the result with the +0x68 object's +0xC word) when the
// entry's +4 byte is set, or the +0x30 method with the entry's first
// word (accumulating 1 and the result). The totals land at +0x58/+0x5C,
// the entry at index +0x54 is cleared, the +0x68 object's +0x10 word is
// zeroed, the +0x80 method runs again, and the chain from fn_1_151008
// is installed at self->8->0x10; returns 1.
#include "rel/twins.h"

extern "C" void* fn_1_151008(void* allocator, void* arg);

struct Rel151148Entry {
    void* f0;      // 0x00
    u8 f4;         // 0x04
    u8 pad5[3];
    u32 f8;        // 0x08
    u8 fC;         // 0x0C
    u8 fD;         // 0x0D
    u8 padE[2];
};                 // 0x10 bytes

struct Rel151148Slot {
    u8 pad0[0xC];
    u32 fC;        // 0x0C
};

struct Rel151148Inner {
    void* f0;                 // 0x00
    void** vptr;              // 0x04
    u8 pad8[0x50 - 8];
    Rel151148Entry* entries;  // 0x50
    u32 f54;                  // 0x54
    u32 f58;                  // 0x58
    u32 f5C;                  // 0x5C
    u32 f60;                  // 0x60
    u32 f64;                  // 0x64
    Rel151148Slot* f68;       // 0x68
};

struct Rel151148Mid {
    u8 pad0[8];
    Rel151148Inner* f8;       // 0x08
};

struct Rel151148Self {
    void* allocator;          // 0x00
    u8 pad4[4];
    Rel151148Mid* f8;         // 0x08
};

extern "C" int fn_1_151148(Rel151148Self* self) {
    Rel151148Inner* inner = self->f8->f8;
    inner->f58 = 0;
    inner->f5C = 0;
    inner->f60 = 0;
    inner->f64 = 0;
    inner->f54 = 0;
    u32 acc1 = 0;
    u32 acc2 = 0;
    Rel151148Entry* entries = inner->entries;
    for (u32 i = 0; entries[i].f0 != 0; i++) {
        Rel151148Entry* entry = &entries[i];
        ((void (*)(void*, void*))inner->vptr[0x20])(inner, entry->f0);
        if (entry->f4 != 0) {
            Rel151148Slot* slot = inner->f68;
            u32 word = slot->fC;
            acc1 += word;
            int r = ((int (*)(void*, void*))inner->vptr[0xC])(inner, slot);
            acc2 += (u32)r * word;
        } else {
            acc1 += 1;
            int r = ((int (*)(void*, void*))inner->vptr[0xC])(inner, entry->f0);
            acc2 += (u32)r;
        }
    }
    inner->f58 = acc1;
    inner->f5C = acc2;
    Rel151148Entry* sel = &entries[inner->f54];
    *(u32*)((char*)sel->f0 + 0x10) = 0;
    sel->f8 = 0;
    sel->fC = 0;
    sel->fD = 0;
    ((void (*)(void*, void*))inner->vptr[0x20])(inner, sel->f0);
    void* node = fn_1_151008(self->allocator, self->f8);
    *(void**)((char*)self->f8 + 0x10) = node;
    return 1;
}
