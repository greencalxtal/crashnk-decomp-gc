#ifndef REL_VV_WELD_H
#define REL_VV_WELD_H

// Shared declarations of the vvWeldSparks / vvWeldSFX classes
// (REL .text 0x20660C..0x207408). Class layout names are placeholders.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct PoolWeld {
    u8 pad0[0x37D];
    u8 flag;    // 0x37D
    s8 guard;   // 0x37E
    u8 pad37F[0x398 - 0x37F];
    u32 sparksSlot;   // 0x398
    u8 pad39C[0x3E0 - 0x39C];
    u32 sfxSlot;    // 0x3E0
    u8 pad3E4[0x408 - 0x3E4];
    u32 spriteSlot;   // 0x408
};
extern "C" PoolWeld lbl_1_bss_5BE28;

static inline void weldOnce(PoolWeld* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" char lbl_80219D14[];

struct WeldNode : SceneBase {
    RefT r0C;
    RefT r10;
    WeldNode() {
        vt = (void**)lbl_80219D14;
        r0C.p = 0;
        r10.p = 0;
    }
    ~WeldNode() { vt = (void**)lbl_80219D14; }
};

#endif
