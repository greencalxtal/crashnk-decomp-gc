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

void fn_1_1787BC(u8* key, BitStream* stream);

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
