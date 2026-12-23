// REL unit .text 0x1776D0..0x17771C: RSA key pair constructor. Stores its
// owner at +0, then fn_1_177CB8 makes a 16-bit modulus (+0x18) and private
// exponent (+0x1C) from the RNG at lbl_1_bss_49064 + 0x1C (e = 3).

#include "rel/rsa_bits.h"

extern "C" {
extern void* lbl_1_bss_49064;
void fn_1_177CB8(u32 bits, void* rng, u32* pn, u32* pd);

void* fn_1_1776D0(void* self, void* owner) {
    RsaBox* b = (RsaBox*)self;
    b->owner = owner;
    fn_1_177CB8(16, (u8*)lbl_1_bss_49064 + 0x1C, &b->n, &b->d);
    return self;
}
}
