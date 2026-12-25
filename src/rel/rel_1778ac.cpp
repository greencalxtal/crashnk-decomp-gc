// Only .text 0x1778AC..0x177CB8; the neighbours live in other units.
// REL unit .text 0x177758..0x1782E0: bitstream read/write helpers
// (the unaligned merge loops of rel_1783d0.cpp in both directions),
// the prime-generation helpers (trial division over the table at
// lbl_1_rodata_16A08, Miller-Rabin fn_1_178154, random candidate
// fn_1_177E24 through the rng object's slot 0x14, candidate search
// fn_1_177D78, extended-gcd fn_1_177EC8, key generation
// fn_1_177CB8), and fn_1_178244 (per-byte modular exponentiation).
// fn_1_177B28 reads 0x200 bits into a stack buffer, transforms it
// with fn_1_178244 and fn_1_17A394 into the arg0+0x20 area.
//
// EQUIVALENT: same loads, stores and calls; GC/2.7 scheduling differs
// in the bit loops and the gcd swap sequences.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed long s32;

struct BitWriter {
    u8 pad00[4];
    u8* buf;          // +0x04
    u32 cap;          // +0x08
    u32 readPos;      // +0x0C (fn_1_177758 source position)
    u32 writePos;     // +0x10
};

typedef s32 (*Slot14Fn)(void* self, s32 arg);

static inline u8 mergeMask(u32 chunk) {
    return chunk == 8 ? 0 : (u8)~(((1 << chunk) - 1));
}

extern "C" void fn_1_177758(void* unused, BitWriter* w, u8* out);

extern "C" s32 fn_1_17789C(void* arg0, s32 arg1, s32* arg2);

static inline void writeBits32(BitWriter* w, const u8* src, u32 srcOff) {
    u32 dstBit = w->writePos;
    if (dstBit + 0x20 <= w->cap) {
        u32 remaining = 0x20;
        u32 srcBit = 0;
        if ((dstBit & 7) == 0) {
            u32 dstByte = dstBit >> 3;
            for (int i = 0; i < 4; i++) {
                w->buf[dstByte] = src[srcOff + i];
                dstByte++;
            }
            dstBit = dstByte * 8;
            srcBit = 32;
            remaining = 0;
        }
        while (remaining != 0) {
            u32 srcOff2 = srcBit & 7;
            u32 dstOff = dstBit & 7;
            u32 chunk = 8 - srcOff2;
            u32 dstRoom = 8 - dstOff;
            if (remaining < chunk) {
                chunk = remaining;
            }
            if (chunk < dstRoom) {
                dstRoom = chunk;
            }
            chunk = dstRoom;
            u8 masked;
            if (chunk == 8) {
                masked = 0;
            } else {
                masked = w->buf[dstBit >> 3] & ~(((1 << chunk) - 1) << dstOff);
            }
            w->buf[dstBit >> 3] = masked;
            u8 bits;
            if (chunk == 8) {
                bits = src[srcOff + (srcBit >> 3)];
            } else {
                bits = ((1 << chunk) - 1) & (src[srcOff + (srcBit >> 3)] >> srcOff2);
            }
            srcBit += chunk;
            dstBit += chunk;
            w->buf[dstBit >> 3] = w->buf[dstBit >> 3] | (bits << dstOff);
            remaining -= chunk;
        }
        w->writePos += 0x20;
    }
}

extern "C" void fn_1_1778AC(u8* arg0, BitWriter* w) {
    writeBits32(w, arg0, 4);
    writeBits32(w, arg0, 0x18);
}

extern "C" void fn_1_178244(u32* modp, u32* expPtr, const u8* src, s32 count, s8* out);
extern "C" void fn_1_17A394(const u8* src, unsigned short len, unsigned short bits, u8* dst);

extern "C" void fn_1_177B28(u8* arg0, BitWriter* w) {
    u8 sp8[64];
    u32 srcBit = w->readPos;
    if (srcBit + 0x200 <= w->writePos) {
        u32 remaining = 0x200;
        u32 dstBit = 0;
        if ((srcBit & 7) == 0) {
            u32 srcByte = srcBit >> 3;
            for (int i = 0; i < 0x40; i++) {
                sp8[i] = w->buf[srcByte];
                srcByte++;
            }
            srcBit = srcByte * 8;
            dstBit = 0x200;
            remaining = 0;
        }
        while (remaining != 0) {
            u32 dstOff = dstBit & 7;
            u32 srcOff = srcBit & 7;
            u32 chunk = 8 - dstOff;
            u32 srcRoom = 8 - srcOff;
            if (remaining < chunk) {
                chunk = remaining;
            }
            if (chunk < srcRoom) {
                srcRoom = chunk;
            }
            chunk = srcRoom;
            u8 masked;
            if (chunk == 8) {
                masked = 0;
            } else {
                masked = sp8[dstBit >> 3] & ~(((1 << chunk) - 1) << dstOff);
            }
            sp8[dstBit >> 3] = masked;
            u8 bits;
            if (chunk == 8) {
                bits = w->buf[srcBit >> 3];
            } else {
                bits = ((1 << chunk) - 1) & (w->buf[srcBit >> 3] >> srcOff);
            }
            dstBit += chunk;
            srcBit += chunk;
            sp8[dstBit >> 3] = sp8[dstBit >> 3] | (bits << dstOff);
            remaining -= chunk;
        }
        w->readPos += 0x200;
    }
    fn_1_178244((u32*)(arg0 + 0x18), (u32*)(arg0 + 0x1C), sp8, 0x10, (s8*)(arg0 + 8));
    fn_1_17A394(arg0 + 8, 0x10, 0x400, arg0 + 0x20);
}

extern u32 lbl_1_rodata_16A08[];

extern "C" u8 fn_1_17810C(u32 n);

extern "C" u8 fn_1_178154(u32 n, s32 a);

extern "C" s32 fn_1_177E24(s32 bits, void** rng);

extern "C" u32 fn_1_177D78(s32 bits, void** rng);

extern "C" void fn_1_177EC8(u32* a, u32* b, u32* x, u32* y, u32* g);

extern "C" void fn_1_177CB8(s32 arg0, void** arg1, s32* arg2, s32* arg3);

extern "C" void fn_1_178244(u32* modp, u32* expPtr, const u8* src, s32 count, s8* out);
