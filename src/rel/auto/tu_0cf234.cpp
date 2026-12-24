// REL unit .text 0xCF234..0xCF8AC (cold, weapons/items): fn_1_CF234 reads one
// compressed record from the bit stream into a 0x44-byte object.
//
//   +0x0C pos[3]  16-bit fields in [-2500, 2500] (fn_1_28A70), each added to
//                 the reference vector from fn_1_AE61C
//   +0x20         signed 8-bit int (magnitude, then a sign bit)
//   +0x24         signed 8-bit int (magnitude, then a sign bit)
//   +0x28 quat[4] 8-bit fields in [-1, 1] (fn_1_62AC0)
//   +0x38, +0x39  single-bit flags stored as bytes
//   +0x3C         signed 3-bit int (magnitude, then a sign bit)
//   +0x40         single-bit flag stored as a byte
//
// Bit stream (reader layout): buffer +0x4, position in bits +0xC, capacity in
// bits +0x10. Bits are read LSB first; a field that does not fit reads as zero
// and does not advance the position.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct BitStream {
    u32 _00;
    u8* data;   // 0x04
    u32 _08;
    u32 pos;    // 0x0C
    u32 limit;  // 0x10
};

struct Rec {
    u8 _00[0x0C];
    f32 pos[3];   // 0x0C
    u8 _18[0x08];
    s32 v20;      // 0x20
    s32 v24;      // 0x24
    f32 quat[4];  // 0x28
    u8 f38;       // 0x38
    u8 f39;       // 0x39
    u8 _3A[2];
    s32 v3C;      // 0x3C
    u8 f40;       // 0x40
};

extern "C" void fn_1_AE61C(f32* out, void* obj);
extern "C" void fn_1_28A70(void* bs, f32* out, s32 bits, f32 lo, f32 hi);
extern "C" void fn_1_62AC0(void* bs, f32* out, u32 nbits, f32 lo, f32 hi);
extern "C" void* lbl_1_bss_28B0;

static u32 readBits(BitStream* s, u32 n) {
    u32 raw = 0;
    if (s->pos + n <= s->limit) {
        for (u32 i = 0; i < n; i++) {
            u32 bit = s->pos + i;
            raw |= ((s->data[bit >> 3] >> (bit & 7)) & 1) << i;
        }
        s->pos += n;
    }
    return raw;
}

static u8 readBit(BitStream* s) {
    u32 p = s->pos;
    if (p + 1 > s->limit) return 0;
    s->pos = p + 1;
    return (s->data[p >> 3] >> (p & 7)) & 1;
}

static s32 readSigned(BitStream* s, u32 n) {
    s32 v = (s32)readBits(s, n);
    if (readBit(s)) {
        v = -v;
    }
    return v;
}

extern "C" void fn_1_CF234(Rec* r, BitStream* s) {
    f32 base[3];

    fn_1_AE61C(base, *(void**)((u8*)lbl_1_bss_28B0 + 0x17C));
    fn_1_28A70(s, r->pos, 16, -2500.0f, 2500.0f);
    r->pos[0] = r->pos[0] + base[0];
    r->pos[1] = r->pos[1] + base[1];
    r->pos[2] = r->pos[2] + base[2];

    fn_1_62AC0(s, r->quat, 8, -1.0f, 1.0f);

    r->v24 = readSigned(s, 8);
    r->v20 = readSigned(s, 8);
    r->f38 = readBit(s);
    r->f39 = readBit(s);
    r->v3C = readSigned(s, 3);
    r->f40 = readBit(s);
}
