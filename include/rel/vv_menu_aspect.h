#ifndef REL_VV_MENU_ASPECT_H
#define REL_VV_MENU_ASPECT_H

// Meta registry of the menu aspect / color changer classes
// (REL .text 0x1E2F30..0x1E3958).
#include "rel/vv_particle.h"

struct Pool55528 {
    u8 pad0[0x2B1];
    u8 flag;    // 0x2B1
    s8 guard;   // 0x2B2
    u8 pad2B3[0x3C8 - 0x2B3];
    u32 gradientAspect;    // 0x3C8 (lbl_1_bss_558F0)
    u32 defaultAspect;     // 0x3CC (lbl_1_bss_558F4)
    u8 pad3D0[0x3E0 - 0x3D0];
    u32 gradientColor;     // 0x3E0 (lbl_1_bss_55908)
};
extern "C" Pool55528 lbl_1_bss_55528;

static inline void menuOnce(Pool55528* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#endif
