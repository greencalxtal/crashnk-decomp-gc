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
void fn_1_177758(void* unused, BitReader* r, u8* dst) {
    read_bits(r, dst, 32);
}

void* fn_1_17789C(void* a, void* b, u32* c) {
    ((u32*)a)[1] = *c;
    return b;
}

// Writes two 32-bit words from src (at +4 and +0x18) into the writer.
void fn_1_1778AC(const u8* src, BitWriter* w) {
    write_bits(w, src + 4, 32);
    write_bits(w, src + 0x18, 32);
}

// Reads 512 bits into a stack block (zeroed here, retail leaves it unread when
// skipped), then the 16 words are raised to d mod n into the box's +8 bytes.
void fn_1_177B28(RsaBox* b, BitReader* r) {
    u8 buf[64] = {0};
    read_bits(r, buf, 512);
    fn_1_178244(&b->n, &b->d, buf, 16, b->out);
    fn_1_17A394(b->out, 16, 0x400, &b->x20);
}

// Generates p and q (8 bits each, distinct) with gcd(phi, 3) == 1, n = p*q,
// phi = (p-1)(q-1), and writes n and d = phi - Y to the out pointers.
void fn_1_177CB8(u32 bits, void* rng, u32* pn, u32* pd) {
    s32 half = (s32)bits / 2;
    u32 p, q;
    for (;;) {
        do {
            p = fn_1_177D78((u32)half, rng);
            q = fn_1_177D78((u32)half, rng);
        } while (p == q);
        u32 phi = (p - 1) * (q - 1);
        u32 n = p * q;
        u32 e = 3, X, Y, Z;
        fn_1_177EC8(&phi, &e, &X, &Y, &Z);
        if (Z != 1) {
            continue;
        }
        *pn = n;
        *pd = phi - Y;
        return;
    }
}

// Random prime of `bits` bits: top bit set, odd, trial-divided, then five
// Miller-Rabin rounds with random bases.
u32 fn_1_177D78(u32 bits, void* rng) {
    u32 top = 1u << (bits - 1);
    for (;;) {
        u32 c = fn_1_177E24(bits, rng) | top | 1;
        if (!fn_1_17810C(c)) {
            continue;
        }
        bool ok = true;
        for (u32 i = 0; i < 5 && ok; i++) {
            u32 base = fn_1_177E24(bits, rng);
            ok = fn_1_178154(c, base) != 0;
        }
        if (ok) {
            return c;
        }
    }
}

// Random value of `bits` bits, built from 16-bit RNG draws (vtable slot +0x14).
u32 fn_1_177E24(u32 bits, void* rng) {
    u32 r = 1;
    for (s32 rem = (s32)bits - 16; rem >= 0; rem -= 16) {
        r |= rng_next(rng, 0xFFFF);
        r <<= 16;
    }
    r |= rng_next(rng, 0xFFFF);
    return r & ((1u << bits) - 1);
}

// Binary extended gcd. Shares the common power of two out, then on exit
// X*b + Y*a = Z up to the shift; all three are shifted back by k.
void fn_1_177EC8(u32* pa, u32* pb, u32* px, u32* py, u32* pz) {
    if (*pa < *pb) {
        u32 t = *pa;
        *pa = *pb;
        *pb = t;
    }
    u32 a = *pa, b = *pb;
    u32 k = 0;
    while (!(a & 1) && !(b & 1)) {
        a >>= 1;
        b >>= 1;
        k++;
    }
    *pa = a;
    *pb = b;

    u32 X = 1, Y = 0, Z = a;
    u32 t0 = b, t9 = a - 1, t10 = b;
    for (;;) {
        if (!(Z & 1)) {
            if ((X & 1) || (Y & 1)) {
                X += b;
                Y += a;
            }
            X >>= 1;
            Y >>= 1;
            Z >>= 1;
        }
        if (!(t10 & 1) || Z < t10) {
            u32 tmp = X;
            X = t0;
            t0 = tmp;
            tmp = Y;
            Y = t9;
            t9 = tmp;
            tmp = Z;
            Z = t10;
            t10 = tmp;
        }
        if (!(Z & 1)) {
            continue;
        }
        while (X < t0 || Y < t9) {
            X += b;
            Y += a;
        }
        X -= t0;
        Y -= t9;
        Z -= t10;
        if (t10 != 0) {
            continue;
        }
        break;
    }
    while (X >= b && Y >= a) {
        X -= b;
        Y -= a;
    }
    *px = X << k;
    *py = Y << k;
    *pz = Z << k;
}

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
void fn_1_178244(const u32* pn, const u32* pe, const u8* in, s32 count, u8* out) {
    u32 n = *pn;
    for (s32 i = 0; i < count; i++) {
        u32 x = be32(in + 4 * i);
        u32 r = 1;
        for (u32 e = *pe; e != 0; e >>= 1) {
            if (e & 1) {
                r = r * x % n;
            }
            x = x * x % n;
        }
        out[i] = (u8)r;
    }
}
}
