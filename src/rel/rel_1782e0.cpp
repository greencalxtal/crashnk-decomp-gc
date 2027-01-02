// REL unit .text 0x1782E0..0x178390: RSA box seeding. Stores its owner at +0,
// takes the RNG word (max 0x7FFFFFFF) into +4, 16 RNG bytes into +8, then
// fn_1_17A394 on them with the box's aux field at +0x1C.

#include "rel/rsa_bits.h"
#include "ig/ig_vtable_header.h"

// Same call as rng_next (vtable slot +0x14 of the RNG object), as a virtual call
// so the vptr is loaded into r12 like retail.
struct Rng {
    IG_MWCC_VT_HEADER();
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual u32 next14(u32 max);
};
static inline u32 rng_call(void* rng, u32 max) {
    return ((Rng*)rng)->next14(max);
}

extern "C" {
extern void* lbl_1_bss_49064;
void fn_1_17A394(void* p, u32 n, u32 m, void* q);

void* fn_1_1782E0(void* self, void* owner) {
    RsaBox* b = (RsaBox*)self;
    b->owner = owner;
    b->len = rng_call((u8*)lbl_1_bss_49064 + 0x1C, 0x7FFFFFFF);
    for (u32 i = 0; i < 16; i++) {
        b->out[i] = (u8)rng_call((u8*)lbl_1_bss_49064 + 0x1C, 0xFF);
    }
    fn_1_17A394(b->out, 16, 0x400, &b->d);
    return self;
}
}
