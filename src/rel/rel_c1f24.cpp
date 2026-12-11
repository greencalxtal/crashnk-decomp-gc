// REL unit .text 0xC1F24..0xC26BC (weapons/items: item flag/parameter
// bit-stream reader; auto unit tu_0c1f24).
//
// fn_1_C1F24(self, stream) reads the item descriptor from a bit stream:
// a 22-bit flag mask (byte-swapped), a 1-bit "has parameters" flag that gates
// the 5-bit and 2-bit parameter words, then for every set mask bit a 1-bit
// value into self+8, plus the per-bit extras: bit 3 reads the +0x10 byte,
// bit 8 reads the +0xC two-bit word, bit 0x15 reads the +0x11 byte and, when
// that byte is clear, a 0x10-byte vector from the stream that is added to the
// manager's +0x17C vector and stored at self+0x14/+0x18/+0x1C.
//
// The bit reader is the inlined byte-wise copier (source low bits first,
// result low bits first); it returns 0 and consumes nothing when the stream
// would run past its limit. Bit values are byte-swapped after 22/5/2-bit
// reads, as retail does.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c1f24.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct BitStream {
    u8 pad0[4];
    u8* data;  // 0x04
    u8 pad8[4];
    u32 pos;    // 0x0C
    u32 limit;  // 0x10
};

struct Self {
    u8 pad0[4];
    u32 f4;  // 0x04
    u32 f8;  // 0x08
    u32 fC;  // 0x0C
    u8 b10;  // 0x10
    u8 b11;  // 0x11
    u8 pad12[2];
    f32 x14;  // 0x14
    f32 y18;  // 0x18
    f32 z1C;  // 0x1C
    u8 b20;   // 0x20
    u8 pad21[3];
    u32 f24;  // 0x24
    u32 f28;  // 0x28
};

struct Mgr {
    u8 pad0[0x17C];
    void* f17C;  // 0x17C
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_15330;
extern f32 lbl_1_rodata_15334;

void fn_1_AE61C(Vec3* out, void* src);
void fn_1_28A70(void* stream, Vec3* out, s32 size, f32 a, f32 b);
}

static u32 readBits(BitStream* bs, int n) {
    u32 pos = bs->pos;
    if (pos + n > bs->limit) {
        return 0;
    }
    u32 out = 0;
    for (int k = 0; k < n; k++) {
        u32 bit = (bs->data[(pos + k) >> 3] >> ((pos + k) & 7)) & 1;
        out |= bit << k;
    }
    bs->pos = pos + n;
    return out;
}

static u32 bswap32(u32 v) {
    return (v << 24) | ((v << 8) & 0x00FF0000) | ((v >> 8) & 0x0000FF00) |
           (v >> 24);
}

// Retail's bit stream object is the second argument.
extern "C" void fn_1_C1F24(Self* self, BitStream* bs) {
    self->f4 = bswap32(readBits(bs, 0x16));
    self->b20 = (u8)readBits(bs, 1);
    self->f8 = 0;
    if (readBits(bs, 1)) {
        self->f24 = bswap32(readBits(bs, 5));
        self->f28 = bswap32(readBits(bs, 2));
    } else {
        self->f24 = 0;
        self->f28 = 0;
    }
    if (self->f4) {
        for (int i = 0; i < 0x16; i++) {
            u32 mask = 1u << i;
            if (!(self->f4 & mask)) {
                continue;
            }
            if (readBits(bs, 1)) {
                self->f8 |= mask;
            }
            switch (i) {
            case 3:
                self->b10 = (u8)readBits(bs, 1);
                break;
            case 8:
                self->fC = bswap32(readBits(bs, 2));
                break;
            case 0x15: {
                self->b11 = (u8)readBits(bs, 1);
                if (!self->b11) {
                    Vec3 base;
                    fn_1_AE61C(&base, ((Mgr*)lbl_1_bss_28B0)->f17C);
                    Vec3 delta;
                    fn_1_28A70(bs, &delta, 0x10, lbl_1_rodata_15330,
                               lbl_1_rodata_15334);
                    self->x14 = base.x + delta.x;
                    self->y18 = base.y + delta.y;
                    self->z1C = base.z + delta.z;
                }
                break;
            }
            default:
                break;
            }
        }
    }
}
