//@ group: fn_1_16C880
//@ reference: fn_1_16C880
// 1188 B, 2 copies, no relocations: every copy is the same instruction stream.
// Bit-stream record writer (stream: data +4, bit capacity +8, start +0xC,
// bit position +0x10). Writes an 8-bit tag 6, reserves 16 bits, writes the low
// byte of the object's +8 halfword, calls vtable slot 0x14 of the object (vptr
// at +4) with the stream and the recorded start, patches the 16-bit length of
// what the call wrote at the reserved position, restores the position and
// aligns to the next byte when it fits. put_bits copies n bits of the value
// LSB first (the retail bswap plus big-endian byte walk), and like retail only
// checks that 8 more bits fit before writing.
#include "rel/twins.h"

struct Eq16C880Stream {
    u8 pad0[4];
    u8* data;       // 0x04
    u32 cap;        // 0x08
    u32 start;      // 0x0C
    u32 bit;        // 0x10
};

struct Eq16C880Vt {
    void* slots[6]; // +0x14 is slot 5
};

struct Eq16C880Obj {
    u32 pad0;       // 0x00
    Eq16C880Vt* vt; // 0x04
    unsigned short f8;  // 0x08
};

static void put_bits(Eq16C880Stream* s, u32 value, u32 n) {
    u32 pos = s->bit;
    if (pos + 8 > s->cap) return;
    for (u32 i = 0; i < n; i++) {
        u32 p = pos + i;
        if ((value >> i) & 1) s->data[p >> 3] |= 1 << (p & 7);
        else s->data[p >> 3] &= ~(1 << (p & 7));
    }
    s->bit = pos + n;
}

extern "C" void ${name}(void* unused, Eq16C880Obj* obj, Eq16C880Stream* s) {
    put_bits(s, 6, 8);
    u32 saved = s->bit;
    if (s->bit + 0x10 <= s->cap) s->bit += 0x10;
    put_bits(s, obj->f8, 8);
    u32 start = s->start;
    u32 before = s->bit;
    ((void (*)(Eq16C880Obj*, Eq16C880Stream*, u32))obj->vt->slots[5])(obj, s, start);
    u32 after = s->bit;
    s->bit = saved;
    put_bits(s, after - before, 16);
    s->bit = after;
    if ((s->bit & 7) != 0) {
        u32 pad = 8 - (s->bit & 7);
        if (s->bit + pad <= s->cap) s->bit += pad;
    }
}
