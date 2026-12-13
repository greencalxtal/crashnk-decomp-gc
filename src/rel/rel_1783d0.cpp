// REL unit .text 0x1783D0..0x1789A0: bitstream helpers over the
// writer at arg1 (buffer at +4, capacity in bits at +8, read bit
// position at +0xC, write bit position at +0x10), plus the modular
// exponentiation helper fn_1_178934 (out[i] = src[i]^3 mod *modp).
//   fn_1_1783D0 writes 32 bits from src+4 into the buffer at the
//     write position (byte-aligned fast path, else bit-by-bit merge).
//   fn_1_17851C reads 32 bits at the read position into a stack word,
//     merges the buffer bits into the 4 bytes at arg0+0x18, advances
//     the read position, and returns whether the stack word equals
//     the word at arg0+4.
//   fn_1_1787BC exponentiates its source bytes (arg0+8, count 0x10,
//     modulus at arg0+0x18) into a 64-byte stack buffer and writes
//     0x200 bits of it into the buffer at the write position.
//
// EQUIVALENT: same loads/stores and bit loops; GC/2.7 scheduling of
// the unaligned merge loop differs in places.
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
    u32 cap;          // +0x08 capacity in bits
    u32 readPos;      // +0x0C
    u32 writePos;     // +0x10
};

extern "C" void fn_1_178934(u32* modp, u8* src, s32 count, u32* out);

extern "C" void fn_1_1783D0(u8* src, BitWriter* w) {
    u32 dstBit = w->writePos;
    if (dstBit + 0x20 <= w->cap) {
        u32 remaining = 0x20;
        u32 srcBit = 0;
        if ((dstBit & 7) == 0) {
            u32 dstByte = dstBit >> 3;
            for (int i = 0; i < 4; i++) {
                w->buf[dstByte] = src[4 + srcBit];
                srcBit++;
                dstByte++;
            }
            dstBit = dstByte * 8;
            srcBit *= 8;
            remaining = 0;
        }
        while (remaining != 0) {
            u32 srcOff = srcBit & 7;
            u32 dstOff = dstBit & 7;
            u32 chunk = 8 - srcOff;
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
                bits = src[4 + (srcBit >> 3)];
            } else {
                bits = ((1 << chunk) - 1) & (src[4 + (srcBit >> 3)] >> srcOff);
            }
            srcBit += chunk;
            dstBit += chunk;
            w->buf[dstBit >> 3] = w->buf[dstBit >> 3] | (bits << dstOff);
            remaining -= chunk;
        }
        w->writePos += 0x20;
    }
}

extern "C" s32 fn_1_17851C(u8* arg0, BitWriter* w) {
    u32 sp8word;
    {
        u32 readBit = w->readPos;
        if (readBit + 0x20 <= w->writePos) {
            u32 remaining = 0x20;
            u32 dstBit = 0;
            u32* sp8 = &sp8word;
            if ((readBit & 7) == 0) {
                u32 srcByte = readBit >> 3;
                for (int i = 0; i < 4; i++) {
                    *(u8*)sp8 = w->buf[srcByte];
                    srcByte++;
                    sp8 = (u32*)((u8*)sp8 + 1);
                }
                readBit = srcByte * 8;
                dstBit = 0;
                remaining = 0;
            }
            while (remaining != 0) {
                u32 dstOff = dstBit & 7;
                u32 srcOff = readBit & 7;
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
                    masked = *(u8*)((u8*)&sp8word + (dstBit >> 3)) & ~(((1 << chunk) - 1) << dstOff);
                }
                *(u8*)((u8*)&sp8word + (dstBit >> 3)) = masked;
                u8 bits;
                if (chunk == 8) {
                    bits = w->buf[readBit >> 3];
                } else {
                    bits = ((1 << chunk) - 1) & (w->buf[readBit >> 3] >> srcOff);
                }
                dstBit += chunk;
                readBit += chunk;
                *(u8*)((u8*)&sp8word + (dstBit >> 3)) = *(u8*)((u8*)&sp8word + (dstBit >> 3)) | (bits << dstOff);
                remaining -= chunk;
            }
            w->readPos += 0x20;
        }
    }
    {
        u32 readBit = w->readPos;
        if (readBit + 0x20 <= w->writePos) {
            u32 remaining = 0x20;
            u32 dstBit = 0;
            if ((readBit & 7) == 0) {
                u32 srcByte = readBit >> 3;
                u32 dstByte = 0;
                for (int i = 0; i < 4; i++) {
                    arg0[0x18 + dstByte] = w->buf[srcByte];
                    srcByte++;
                    dstByte++;
                }
                readBit = srcByte * 8;
                dstBit = dstByte * 8;
                remaining = 0;
            }
            while (remaining != 0) {
                u32 dstOff = dstBit & 7;
                u32 srcOff = readBit & 7;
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
                    masked = arg0[0x18 + (dstBit >> 3)] & ~(((1 << chunk) - 1) << dstOff);
                }
                arg0[0x18 + (dstBit >> 3)] = masked;
                u8 bits;
                if (chunk == 8) {
                    bits = w->buf[readBit >> 3];
                } else {
                    bits = ((1 << chunk) - 1) & (w->buf[readBit >> 3] >> srcOff);
                }
                dstBit += chunk;
                readBit += chunk;
                arg0[0x18 + (dstBit >> 3)] = arg0[0x18 + (dstBit >> 3)] | (bits << dstOff);
                remaining -= chunk;
            }
            w->readPos += 0x20;
        }
    }
    return sp8word == *(u32*)(arg0 + 4);
}

extern "C" void fn_1_1787BC(u8* arg0, BitWriter* w) {
    u8 sp8[64];
    fn_1_178934((u32*)(arg0 + 0x18), arg0 + 8, 0x10, (u32*)sp8);
    u32 dstBit = w->writePos;
    if (dstBit + 0x200 <= w->cap) {
        u32 remaining = 0x200;
        u32 srcBit = 0;
        if ((dstBit & 7) == 0) {
            u32 dstByte = dstBit >> 3;
            u32 srcByte = 0;
            for (int i = 0; i < 0x40; i++) {
                w->buf[dstByte] = sp8[srcByte];
                srcByte++;
                dstByte++;
            }
            dstBit = dstByte * 8;
            srcBit = srcByte * 8;
            remaining = 0;
        }
        while (remaining != 0) {
            u32 srcOff = srcBit & 7;
            u32 dstOff = dstBit & 7;
            u32 chunk = 8 - srcOff;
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
                bits = sp8[srcBit >> 3];
            } else {
                bits = ((1 << chunk) - 1) & (sp8[srcBit >> 3] >> srcOff);
            }
            srcBit += chunk;
            dstBit += chunk;
            w->buf[dstBit >> 3] = w->buf[dstBit >> 3] | (bits << dstOff);
            remaining -= chunk;
        }
        w->writePos += 0x200;
    }
}

extern "C" void fn_1_178934(u32* modp, u8* src, s32 count, u32* out) {
    u32 mod = *modp;
    if (count > 0) {
        for (s32 i = 0; i < count; i++) {
            u32 byte = src[i];
            u32 result = 1;
            u32 exp = 3;
            u32 base = byte;
            while (exp != 0) {
                if ((exp & 1) != 0) {
                    result = (result * base) % mod;
                }
                exp >>= 1;
                base = (base * base) % mod;
            }
            out[i] = result;
        }
    }
}
