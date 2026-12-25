// REL unit .text 0x94C48..0x973E4 (kart physics, cold): bit-stream
// serialisation of a kart's network/replay state.
//   fn_1_94C48 (0xF60)  writer: kart state -> bit stream
//   fn_1_95BA8 (0x538)  writer of the 3 floats of the sub-struct at kart+0x4C4
//   fn_1_960E0 (0x1304) reader: bit stream -> kart state (inverse of 94C48)
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same bit layout, field
// offsets, clamps, scales and call sequence as retail. The retail code
// inlines a generic "copy n bits through a byte-swapped stack temporary"
// routine; the bit copy here is a plain loop.
//
// Bit layouts (low bits first, the value is the low n bits of the integer):
//   writer stream: +4 buffer, +8 capacity (bits), +0x10 position (bits)
//   reader stream: +4 buffer, +0xC position (bits), +0x10 capacity (bits)
// A write or read that does not fit is skipped (reads yield 0).
//
// Retail quirk kept: the calls to fn_1_973E4 / fn_1_28194 pass registers
// holding stale values in extra argument slots; the callees only take the
// arguments declared below.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

extern "C" {
void fn_1_28194(void* stream, f32* vec, s32 bits, f32 lo, f32 hi);
void fn_1_28A70(void* stream, f32* vec, s32 bits, f32 lo, f32 hi);
void fn_1_553C4(void* stream, s32 n, f32 value, f32 range);
void fn_1_99DF4(s32 a, s32 id, void* b);
void fn_1_99E58(s32 a, s32 id, void* b);
s32 fn_1_196CF0(u32 a, s32 b, s32 c);
u8 fn_8005A5AC(s32 obj, s32 type);
void fn_1_95BA8(void* sub, void* stream);
void fn_1_973E4(void* sub, void* stream);
extern s32 lbl_1_bss_2049C;
extern s32 lbl_1_bss_4A0F8;
extern s32 lbl_1_bss_4A100;
extern u8* lbl_1_bss_2C318;
}

// Writer stream (+4 buffer, +8 capacity in bits, +0x10 position in bits).
struct WStream {
    u8 pad0[4];
    u8* buf;
    u32 size;
    u8 pad1[4];
    u32 pos;
};

// Reader stream (+4 buffer, +0xC position in bits, +0x10 capacity in bits).
struct RStream {
    u8 pad0[4];
    u8* buf;
    u8 pad1[4];
    u32 pos;
    u32 size;
};

static inline u32 bswap32(u32 x) {
#ifdef PORT
    return x;  // little-endian host: the value is already in stream order
#else
    return (x >> 24) + (((x >> 8) & 0xFF00) + ((x << 8) & 0xFF0000) + (x << 24));
#endif
}

// Copy n bits from data (bit offset 0) into the stream at its position,
// through a byte-swapped copy of v, as retail does (n <= 8 here).
static inline void wbits(WStream* s, u32 v, u32 n) {
    u32 tmp = v;
    u32 dst = s->pos;
    if (dst + n <= s->size) {
        u32 left = n;
        u32 src = 0;
        tmp = bswap32(tmp);
        u8* data = (u8*)&tmp;
        if (n == 8 && (dst & 7) == 0) {
            s->buf[dst >> 3] = data[0];
            src = 8;
            dst = ((dst >> 3) + 1) * 8;
            left = 0;
        }
        while (left != 0) {
            u32 so = src & 7;
            u32 d = dst & 7;
            u32 a = 8 - so;
            u32 b = 8 - d;
            if (left < a) a = left;
            if (a < b) b = a;
            u8 keep = 0;
            if (b != 8) keep = s->buf[dst >> 3] & ~(((1 << b) - 1) << d);
            s->buf[dst >> 3] = keep;
            u8 bits;
            if (b == 8)
                bits = data[src >> 3];
            else
                bits = ((1 << b) - 1) & ((s32)data[src >> 3] >> so);
            src += b;
            dst += b;
            s->buf[(dst - b) >> 3] |= (u8)(bits << d);
            left -= b;
        }
        s->pos += n;
    }
}

static inline void wbit(WStream* s, u32 on) {
    u32 p = s->pos;
    if (p + 1 <= s->size) {
        s->pos = p + 1;
        if (on)
            s->buf[p >> 3] |= (u8)(1u << (p & 7));
        else
            s->buf[p >> 3] &= (u8)~(1u << (p & 7));
    }
}

// Read n bits (n <= 8) at the current position into a zeroed temporary, then
// byte-swap it (retail's generic copy); 0 when they do not fit.
static inline u32 rbits(RStream* s, u32 n) {
    u32 src = s->pos;
    if (src + n > s->size) return 0;
    u32 tmp = 0;
    u32 dst = 0;
    u32 left = n;
    u8* data = (u8*)&tmp;
    if (n == 8 && (src & 7) == 0) {
        data[0] = s->buf[src >> 3];
        src = ((src >> 3) + 1) * 8;
        dst = 8;
        left = 0;
    }
    while (left != 0) {
        u32 so = dst & 7;
        u32 d = src & 7;
        u32 a = 8 - so;
        u32 b = 8 - d;
        if (left < a) a = left;
        if (a < b) b = a;
        u8 keep = 0;
        if (b != 8) keep = data[dst >> 3] & ~(((1 << b) - 1) << so);
        data[dst >> 3] = keep;
        u8 bits;
        if (b == 8)
            bits = s->buf[src >> 3];
        else
            bits = ((1 << b) - 1) & ((s32)s->buf[src >> 3] >> d);
        data[dst >> 3] |= (u8)(bits << so);
        dst += b;
        src += b;
        left -= b;
    }
    s->pos += n;
    return bswap32(tmp);
}

static inline u32 rbit(RStream* s) {
    u32 p = s->pos;
    if (p + 1 > s->size) return 0;
    s->pos = p + 1;
    return (s->buf[p >> 3] & (1u << (p & 7))) != 0;
}

// min(v, hi), then 0 when that is not positive (the retail clamp order).
static inline f32 clampf(f32 v, f32 hi) {
    f32 m = hi;
    if (v < hi) m = v;
    if (m > 0.0f) {
        if (!(v < hi)) v = hi;
    } else {
        v = 0.0f;
    }
    return v;
}

// 0x94C48: kart state -> bit stream.
extern "C" void fn_1_94C48(void* self, void* stream) {
    WStream* s = (WStream*)stream;
    f32 vec[3];
    u32 state;

    wbits(s, U32(self, 0x3A0), 8);
    wbits(s, U32(self, 0x3E0), 4);
    wbits(s, U32(self, 0x4C0), 4);
    wbits(s, U32(self, 0x430), 4);
    wbits(s, (u32)((clampf(F32(self, 0x45C), 1.0f) - 0.0f) * 15.0f), 4);
    wbits(s, (u32)((clampf(F32(self, 0x4BC), 5.0f) - 0.0f) * 51.0f), 8);
    fn_1_95BA8((u8*)self + 0x4C4, stream);
    vec[0] = F32(self, 0x440);
    vec[1] = F32(self, 0x444);
    vec[2] = F32(self, 0x448);
    fn_1_28194(stream, vec, 8, -1.0f, 1.0f);
    state = U32(self, 0x3E0);
    if ((s32)state == 6 || (s32)state == 5) {
        wbits(s, (u32)((clampf(F32(self, 0x49C), 4.0f) - 0.0f) * 63.75f), 8);
        wbits(s, U32(self, 0x4A0), 4);
        wbits(s, U32(self, 0x4A4), 4);
        fn_1_553C4(stream, 8, F32(self, 0x4A8), 1.0f);
        fn_1_553C4(stream, 8, F32(self, 0x4AC), 10.0f);
        wbit(s, U8(self, 0x4B0));
        wbit(s, U8(self, 0x4B1));
    }
    state = U32(self, 0x3E0);
    if ((s32)state == 0xD || (s32)state == 1) {
        wbits(s, (u32)((clampf(F32(self, 0x4E0), 1.0f) - 0.0f) * 255.0f), 8);
    }
    wbit(s, U8(self, 0x458));
}

// 0x95BA8: three clamped 8-bit floats (scale 255/100, 255/10, 255/10).
extern "C" void fn_1_95BA8(void* self, void* stream) {
    WStream* s = (WStream*)stream;
    wbits(s, (u32)((clampf(F32(self, 0x0), 100.0f) - 0.0f) * 2.55f), 8);
    wbits(s, (u32)((clampf(F32(self, 0x4), 10.0f) - 0.0f) * 25.5f), 8);
    wbits(s, (u32)((clampf(F32(self, 0x8), 10.0f) - 0.0f) * 25.5f), 8);
}

// 0x960E0: bit stream -> kart state (inverse of fn_1_94C48).
extern "C" void fn_1_960E0(void* self, void* stream) {
    RStream* s = (RStream*)stream;
    f32 vec[4];
    u32 old = U32(self, 0x3A0);
    u32 v;

    v = rbits(s, 8);
    U32(self, 0x3A0) = v;
    if ((s32)old != S32(self, 0x3A0)) {
        if (U8(self, 0x3A4) != 0) {
            fn_1_99DF4(lbl_1_bss_2049C, S32(self, 0x3A0), (u8*)self + 0x50);
        } else {
            fn_1_99E58(lbl_1_bss_2049C, S32(self, 0x3A0), (u8*)self + 0x50);
        }
        S32(self, 0xA8) = 0;
        S32(self, 0xAC) = 0;
        u32 owner = U32(lbl_1_bss_2C318, 4);
        if (owner != 0) {
            s32 a = fn_1_196CF0(owner, lbl_1_bss_4A100, 0);
            if (a != 0 && fn_8005A5AC(a, lbl_1_bss_4A100) != 0) {
            } else {
                a = 0;
            }
            S32(self, 0xA8) = a;
            s32 b = fn_1_196CF0(owner, lbl_1_bss_4A0F8, 0);
            if (b != 0 && fn_8005A5AC(b, lbl_1_bss_4A0F8) != 0) {
            } else {
                b = 0;
            }
            S32(self, 0xAC) = b;
        }
    }
    U32(self, 0x3E0) = rbits(s, 4);
    U32(self, 0x4C0) = rbits(s, 4);
    U32(self, 0x430) = rbits(s, 4);
    v = rbits(s, 4);
    F32(self, 0x45C) = (f32)v * 0.06666667f + 0.0f;
    v = rbits(s, 8);
    F32(self, 0x4BC) = (f32)v * 0.019607844f + 0.0f;
    fn_1_973E4((u8*)self + 0x4C4, stream);
    fn_1_28A70(stream, vec, 8, -1.0f, 1.0f);
    F32(self, 0x440) = vec[0];
    F32(self, 0x444) = vec[1];
    F32(self, 0x448) = vec[2];
    F32(self, 0x44C) = 1.0f;
    u32 state = U32(self, 0x3E0);
    if ((s32)state == 6 || (s32)state == 5) {
        v = rbits(s, 8);
        F32(self, 0x49C) = (f32)v * 0.015686275f + 0.0f;
        U32(self, 0x4A0) = rbits(s, 4);
        U32(self, 0x4A4) = rbits(s, 4);
        v = rbits(s, 7);
        f32 sign = rbit(s) ? 1.0f : -1.0f;
        F32(self, 0x4A8) = (f32)v * 0.007874016f * sign;
        v = rbits(s, 7);
        sign = rbit(s) ? 1.0f : -1.0f;
        F32(self, 0x4AC) = (f32)v * 0.07874016f * sign;
        U8(self, 0x4B0) = (u8)rbit(s);
        U8(self, 0x4B1) = (u8)rbit(s);
    }
    state = U32(self, 0x3E0);
    if ((s32)state == 0xD || (s32)state == 1) {
        v = rbits(s, 8);
        F32(self, 0x4E0) = (f32)v * 0.003921569f + 0.0f;
    }
    U8(self, 0x458) = (u8)rbit(s);
}
