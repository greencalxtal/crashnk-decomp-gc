#ifndef REL_VV_REG_55528_H
#define REL_VV_REG_55528_H

// Shared declarations of the classes registered through the pool at
// lbl_1_bss_55528 (REL .text 0x1E1C2C..0x1E2F08). Names are placeholders: only
// offsets, vtable addresses and call targets are verified from the retail code.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

struct Pool55528 {
    u8 pad0[0x2B1];
    u8 flag;    // 0x2B1
    s8 guard;   // 0x2B2
    u8 pad2B3[0x2C4 - 0x2B3];
    u32 slot2C4;  // 0x2C4 (retail lbl_1_bss_557EC)
    u8 pad2C8[0x2F0 - 0x2C8];
    u32 slot2F0;  // 0x2F0 (retail lbl_1_bss_55818)
    u8 pad2F4[0x3B8 - 0x2F4];
    u32 slot3B8;  // 0x3B8 (retail lbl_1_bss_558E0)
    u8 pad3BC[0x3C4 - 0x3BC];
    u32 slot3C4;  // 0x3C4 (retail lbl_1_bss_558EC)
};
extern "C" Pool55528 lbl_1_bss_55528;
extern "C" char lbl_1_data_292E0[];

static inline void* regSlot(void** slot) { return *slot; }

static inline void regOnce(Pool55528* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#endif
