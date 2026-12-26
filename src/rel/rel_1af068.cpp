// REL unit .text 0x1AF068..0x1AF19C (fn_1_1AF068): append-if-absent on a
// 0x14-byte element array: rejects a null item and a full container
// (capacity at +0, signed compare with the count at +0x10), calls vtable
// slot 2 of the +8 vtable pointer with (self, item, element) for every
// entry and rejects the item when one returns nonzero, otherwise copies
// the 0x14 bytes to the end and bumps the count. Returns 1 when appended,
// 0 otherwise.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores; the
// retail loop spills the finder's stack references (the append-if-absent
// class, cf. rel_1a63c4).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Item {
    u32 w[5];  // 0x14
};

struct Vt {
    void* slots[3];  // +0x08 is slot 2
};

struct Self {
    s32 f0;     // 0x00 capacity
    u8* f4;     // 0x04 array
    Vt* f8;     // 0x08 vtable
    s32 fC;     // 0x0C
    s32 f10;    // 0x10 count
};

struct Finder {
    u8* ok;
    Item* item;
    Self* self;
    inline s32 visit(void* e) {
        if (((u8 (*)(Self*, Item*, void*))self->f8->slots[2])(self, item, e) != 0) {
            *ok = 0;
            return 1;
        }
        return 0;
    }
};

extern "C" s32 fn_1_1AF068(Self* self, Item* item) {
    if (item == 0) return 0;
    if (self->f0 <= self->f10) return 0;
    u8 ok = 1;
    Finder find;
    find.ok = &ok;
    find.item = item;
    find.self = self;
    for (s32 i = 0; i < self->f10; i++) {
        if (find.visit(self->f4 + i * 0x14) == 1) break;
    }
    if (ok == 0) return 0;
    u32* dst = (u32*)(self->f4 + self->f10 * 0x14);
    dst[0] = item->w[0];
    dst[1] = item->w[1];
    dst[2] = item->w[2];
    dst[3] = item->w[3];
    dst[4] = item->w[4];
    self->f10++;
    return 1;
}
