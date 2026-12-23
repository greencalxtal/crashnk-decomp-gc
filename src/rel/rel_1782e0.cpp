// REL unit .text 0x1782E0..0x178390: RSA box seeding. Stores its owner at +0,
// takes the RNG word (max 0x7FFFFFFF) into +4, 16 RNG bytes into +8, then
// fn_1_17A394 on them with the box's aux field at +0x1C.

#include "rel/rsa_bits.h"

extern "C" {
extern void* lbl_1_bss_49064;
void fn_1_17A394(void* p, u32 n, u32 m, void* q);

void* fn_1_1782E0(void* self, void* owner) {
    RsaBox* b = (RsaBox*)self;
    b->owner = owner;
    b->len = rng_next((u8*)lbl_1_bss_49064 + 0x1C, 0x7FFFFFFF);
    for (u32 i = 0; i < 16; i++) {
        b->out[i] = (u8)rng_next((u8*)lbl_1_bss_49064 + 0x1C, 0xFF);
    }
    fn_1_17A394(b->out, 16, 0x400, &b->d);
    return self;
}
}
