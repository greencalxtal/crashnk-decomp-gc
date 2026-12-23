#ifndef REL_VV_SMOKE_H
#define REL_VV_SMOKE_H

// Shared declarations of the vvSmokeGenSimple2 classes (REL .text
// 0x202DD0..0x204DB4). Names are placeholders.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct PoolSmoke {
    u8 pad0[0x371];
    u8 flag;    // 0x371
    s8 guard;   // 0x372
    u8 pad373[0x390 - 0x373];
    u32 listSlot;   // 0x390
    u32 genSlot;    // 0x394
};
extern "C" PoolSmoke lbl_1_bss_5BA08;

static inline void smokeOnce(PoolSmoke* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#endif
