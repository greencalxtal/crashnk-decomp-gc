#ifndef REL_VV_INSTANCED_H
#define REL_VV_INSTANCED_H

// Shared helpers of the instanced-node / transform-source class registrations
// (REL .text 0x17C1C4..0x17D730). Names are placeholders: only offsets and
// call targets are verified from the retail code.

#include "rel/vv_particle.h"

struct Pool492A8 {
    u8 pad0[0x435];
    u8 flag;    // 0x435
    s8 guard;   // 0x436
    u8 pad437[0x458 - 0x437];
    u32 slots[0x10]; // 0x458
};

extern "C" {
extern Pool492A8 lbl_1_bss_492A8;
}

// First use of the meta registry in this TU: a static local with a guard.
static inline void metaOnce(Pool492A8* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#define GET_META(fname, SLOT, PARENT, PSLOT, ACC, NAME, SIZE, INST, FIELDS, A14, A18)   \
    extern "C" void fname(Ref* out) {                                                   \
        Pool492A8* pool = &lbl_1_bss_492A8;                                             \
        metaOnce(pool);                                                                 \
        Ref r = fn_80057240(0, &pool->slots[SLOT], (void*)PARENT, (void*)PSLOT,         \
                            (void*)ACC, NAME, SIZE, (void*)INST, 0, (void*)FIELDS,      \
                            (void*)A14, (void*)A18);                                    \
        *out = r;                                                                       \
    }

#endif
