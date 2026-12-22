#ifndef REL_HUD_PLACE_H
#define REL_HUD_PLACE_H
#include "rel/hud_widget.h"

// The "1st/2nd/3rd/4th" place indicator.
struct HudPlace {
    u8 pad00[4];
    void* vtable;
    u8 pad08[0x1C - 0x08];
    s32 playerIndex; // 0x1C
    u8 pad20[0x30 - 0x20];
    Vec3 pos;        // 0x30
    u8 pad3C[0x58 - 0x3C];
    void* model;     // 0x58
    f32 speed[3];     // 0x5C
    f32 angle[3];     // 0x68
    f32 target[3];    // 0x74
    f32 fast[3];      // 0x80
    u8 spinning[3];  // 0x8C
    u8 pad8F;
    s32 place;       // 0x90
    HudWidget* text; // 0x94
    Vec3 lettersOffset; // 0x98
};

#endif
