// REL unit .text 0x1787BC..0x1789A0: modular-exponent block cipher step.
//
//   fn_1_178934: out[i] = in[i]^3 mod *mod, for i < count.
//   fn_1_1787BC: transforms the 16 key bytes at key+8 with the modulus at
//     key+0x18 and appends the 16 result words (0x200 bits, most significant
//     byte first) to the LSB-first bit stream. Does nothing if they do not fit.
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct BitStream {
    u32 unk0;
    u8* data;
    u32 size; // bits
    u32 unkC;
    u32 pos; // bits
};

extern "C" {
void fn_1_178934(const u32* mod, const u8* in, int count, u32* out);

void fn_1_1787BC(u8* key, BitStream* stream) {
    u32 words[16];
    u8 bytes[64];
    fn_1_178934((const u32*)(key + 0x18), key + 8, 16, words);

    if (stream->pos + 0x200 > stream->size) {
        return;
    }
    // Retail reads the word array as bytes (big-endian).
    for (int i = 0; i < 64; i++) {
        bytes[i] = (u8)(words[i >> 2] >> (24 - ((i & 3) << 3)));
    }

    u32 dst = stream->pos;
    u32 n = 0x200;
    u32 src = 0;
    if ((dst & 7) == 0) {
        u32 byte = dst >> 3;
        for (int i = 0; i < 64; i++) {
            stream->data[byte++] = bytes[i];
        }
        n = 0;
    }
    while (n != 0) {
        u32 srcOff = src & 7;
        u32 dstOff = dst & 7;
        u32 chunk = 8 - srcOff;
        if (n < chunk) {
            chunk = n;
        }
        if (8 - dstOff < chunk) {
            chunk = 8 - dstOff;
        }
        u8 keep = 0;
        if (chunk != 8) {
            keep = stream->data[dst >> 3] & ~(((1 << chunk) - 1) << dstOff);
        }
        stream->data[dst >> 3] = keep;
        u32 value = bytes[src >> 3];
        if (chunk != 8) {
            value = (value >> srcOff) & ((1 << chunk) - 1);
        }
        stream->data[dst >> 3] |= value << dstOff;
        src += chunk;
        dst += chunk;
        n -= chunk;
    }
    stream->pos += 0x200;
}

void fn_1_178934(const u32* mod, const u8* in, int count, u32* out) {
    u32 m = *mod;
    for (int i = 0; i < count; i++) {
        u32 base = in[i];
        u32 result = 1;
        for (u32 e = 3; e != 0; e >>= 1) {
            if (e & 1) {
                result = result * base % m;
            }
            base = base * base % m;
        }
        out[i] = result;
    }
}
}
