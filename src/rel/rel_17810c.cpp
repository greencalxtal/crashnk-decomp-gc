// REL unit .text 0x177758..0x1782B0: bit-stream copies, the RSA keygen chain
// (fn_1_177CB8 -> fn_1_177D78 -> fn_1_177E24 / fn_1_17810C / fn_1_178154,
// binary extended gcd fn_1_177EC8) and the 16-byte RSA block op fn_1_178244.
//
// Retail reads fn_1_17A394 and the RNG through vtable slot +0x14 (see
// rsa_bits.h). fn_1_17810C reads a 308-entry small prime table in .rodata.

#include "rel/rsa_bits.h"

extern "C" {
extern void* lbl_1_bss_49064;
extern const u32 lbl_1_rodata_16A08[];
void fn_1_17A394(void* p, u32 n, u32 m, void* q);

u32 fn_1_17810C(u32 n);
u32 fn_1_178154(u32 n, u32 a);
void fn_1_177EC8(u32* pa, u32* pb, u32* px, u32* py, u32* pz);
void fn_1_178244(const u32* pn, const u32* pe, const u8* in, s32 count, u8* out);
u32 fn_1_177E24(u32 bits, void* rng);
u32 fn_1_177D78(u32 bits, void* rng);
void fn_1_177CB8(u32 bits, void* rng, u32* pn, u32* pd);

// Copies 32 bits from the reader into dst.
void fn_1_177758(void* unused, BitReader* r, u8* dst);

void* fn_1_17789C(void* a, void* b, u32* c);

// Writes two 32-bit words from src (at +4 and +0x18) into the writer.
void fn_1_1778AC(const u8* src, BitWriter* w);

// Reads 512 bits into a stack block (zeroed here, retail leaves it unread when
// skipped), then the 16 words are raised to d mod n into the box's +8 bytes.
void fn_1_177B28(RsaBox* b, BitReader* r);

// Generates p and q (8 bits each, distinct) with gcd(phi, 3) == 1, n = p*q,
// phi = (p-1)(q-1), and writes n and d = phi - Y to the out pointers.
void fn_1_177CB8(u32 bits, void* rng, u32* pn, u32* pd);

// Random prime of `bits` bits: top bit set, odd, trial-divided, then five
// Miller-Rabin rounds with random bases.
u32 fn_1_177D78(u32 bits, void* rng);

// Random value of `bits` bits, built from 16-bit RNG draws (vtable slot +0x14).
u32 fn_1_177E24(u32 bits, void* rng);

// Binary extended gcd. Shares the common power of two out, then on exit
// X*b + Y*a = Z up to the shift; all three are shifted back by k.
void fn_1_177EC8(u32* pa, u32* pb, u32* px, u32* py, u32* pz);

// Trial division by the 308 small primes (n > p and p | n gives composite).
u32 fn_1_17810C(u32 n) {
    for (u32 i = 0; i < 308; i++) {
        u32 p = lbl_1_rodata_16A08[i];
        if (n > p && n % p == 0) {
            return 0;
        }
    }
    return 1;
}

// Miller-Rabin single round for odd n with base a: n-1 = d * 2^v.
u32 fn_1_178154(u32 n, u32 a) {
    u32 n1 = n - 1;
    u32 d = n1;
    u32 v = 0;
    while (!(d & 1)) {
        d >>= 1;
        v++;
    }
    u32 x = 1, base = a;
    for (u32 e = d; e != 0; e >>= 1) {
        if (e & 1) {
            x = x * base % n;
        }
        base = base * base % n;
    }
    if (x == 1 || x == n1) {
        return 1;
    }
    for (u32 j = 0;;) {
        if (j != 0 && x == 1) {
            return 0;
        }
        j++;
        if (j >= v || x == n1) {
            break;
        }
        x = x * x % n;
    }
    return x == n1;
}

// For each big-endian word of `in`, out[i] = (word^e mod n) low byte.
void fn_1_178244(const u32* pn, const u32* pe, const u8* in, s32 count, u8* out);
}
