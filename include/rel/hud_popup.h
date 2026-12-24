// Floating value popup (two recycled text children), main_rel 0xF377C-0xF3F90.
#ifndef REL_HUD_POPUP_H
#define REL_HUD_POPUP_H

#include "rel/hud_f1a7c.h"

struct PopupItem {
    Elem* text;    // 0x00
    Vec3 pos;      // 0x04
    f32 t;         // 0x10
    f32 speed;     // 0x14
};

struct Popup {
    u8 pad0[4];
    void* vtable;          // 0x04
    u8 pad8[0x1C - 8];
    s32 player;            // 0x1C
    u8 pad20[0xA8 - 0x20];
    PopupItem items[2];    // 0xA8
    f32 distance;          // 0xD8
    s32 next;              // 0xDC
    Vec3 target;           // 0xE0
};

extern "C" char lbl_1_data_14350[];
extern "C" const f32 lbl_1_rodata_15AB4;

#endif
