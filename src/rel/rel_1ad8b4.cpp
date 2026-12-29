// REL unit .text 0x1AD8B4..0x1AD9D8 (fn_1_1AD8B4): append-if-absent on a
// 0xC-byte element array (word, word, byte fields): rejects a null item
// and a full container (capacity at +0, signed compare with the count at
// +0x10), calls vtable slot 2 of the +8 vtable pointer with
// (self, item, element) for every entry and rejects the item when one
// returns nonzero, otherwise copies the fields to the end and bumps the
// count. Returns 1 when appended, 0 otherwise.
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
    u32 w0;     // 0x00
    u32 w4;     // 0x04
    u8 b8;      // 0x08
    u8 pad9[3];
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

extern "C" s32 fn_1_1AD8B4(Self* self, Item* item) {
    if (item == 0) return 0;
    if (self->f0 <= self->f10) return 0;
    s32 ok = 1;
    for (s32 i = 0; i < self->f10; i++) {
#ifdef PORT
        if (((bool (*)(Self*, Item*, void*))self->f8->slots[2])(self, item, self->f4 + i * 0xC)) {
#else
        if (((int (*)(Self*, Item*, void*))self->f8->slots[2])(self, item, self->f4 + i * 0xC) != 0) {
#endif
            ok = 0;
            break;
        }
    }
    if (ok == 0) return 0;
    Item* dst = (Item*)(self->f4 + self->f10 * 0xC);
    dst->w0 = item->w0;
    dst->w4 = item->w4;
    dst->b8 = item->b8;
    self->f10++;
    return 1;
}
