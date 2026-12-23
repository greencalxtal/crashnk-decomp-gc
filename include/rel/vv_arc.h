#ifndef REL_VV_ARC_H
#define REL_VV_ARC_H

// Shared declarations of the VV arc classes (REL .text 0x21CF88..0x21E3F4).
// Names are placeholders: only offsets and call targets are verified from the
// retail code.

#include "rel/vv_fire.h"

// Class registry block (retail addresses it all from lbl_1_bss_5E020).
struct ArcBss {
    u8 pad0[0x475];
    u8 flag;    // 0x475
    s8 guard;   // 0x476
    u8 pad477[0x500 - 0x477];
    FRt* group;    // 0x500 (lbl_1_bss_5E520)
    u8 pad504[0x52C - 0x504];
    FRt* list52C;  // 0x52C
    u8 pad530[4];
    FRt* pool;     // 0x534 (lbl_1_bss_5E554)
    u8 pad538[8];
    FRt* list540;  // 0x540
    u8 pad544[4];
    FRt* helper;   // 0x548 (lbl_1_bss_5E568)
    u8 pad54C[0x564 - 0x54C];
    FRt* obj564;   // 0x564
};
extern "C" ArcBss lbl_1_bss_5E020;

static inline void arcOnce(ArcBss* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#endif
