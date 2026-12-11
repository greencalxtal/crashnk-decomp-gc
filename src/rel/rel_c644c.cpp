// REL unit .text 0xC644C..0xC65A4 (weapons: orientation stream read).
//
// fn_1_C644C runs the fn_1_C2F58 base write and reads two bits (LSB first,
// byte-swapped like the 16-bit reader) into +0x40.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct Stream {
    u32 pad0;
    u8* data;      // 0x04
    u8 pad8[4];
    u32 index;     // 0x0C
    u32 count;     // 0x10
};

struct Obj {
    u8 pad0[0x40];
    u32 u40;       // 0x40
};

extern "C" {
void fn_1_C2F58(void* self, void* stream);

static inline u32 readBits(Stream* s, u32 n) {
    u32 pos = s->index;
    if (pos + n > s->count)
        return 0;
    u32 v = 0;
    for (u32 i = 0; i < n; i++)
        v |= (u32)((s->data[(pos + i) >> 3] >> ((pos + i) & 7)) & 1) << i;
    s->index = pos + n;
    return v;
}

static inline u32 bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) |
           (v << 24);
}

void fn_1_C644C(Obj* self, Stream* s) {
    fn_1_C2F58(self, s);
    self->u40 = bswap32(readBits(s, 2));
}
}
