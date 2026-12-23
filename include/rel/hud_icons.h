#ifndef REL_HUD_ICONS_H
#define REL_HUD_ICONS_H
#include "rel/hud_widget.h"

// The column (or row) of up to eight numbered icons.
struct HudIcons {
    s32 unk0;
    void* vtable;       // 0x04
    u8 unk8;
    u8 pad09[0x1C - 0x09];
    s32 unk1C;
    Vec3 pos;           // 0x20
    f32 iconSize[2];    // 0x2C
    bool horizontal;    // 0x34
    u8 pad35[3];
    f32 iconMoveTime;   // 0x38
    f32 iconArcHeight;  // 0x3C
    f32 iconInterval;   // 0x40
    f32 length;         // 0x44
    HudWidget* movingIcon[8]; // 0x48
    HudWidget* icon;    // 0x68
    u8 unk6C;
    u8 pad6D[3];
    s32 numEntries;     // 0x70
    Vec3 iconPos[8];    // 0x74
    Vec3 extraPos;      // 0xD4: position after the last entry
    HudWidget* text[8]; // 0xE0
    Vec3 numberOffset;  // 0x100
    s32 entry[8];       // 0x10C
    void* state[8];     // 0x12C: text of entry i (0 = hidden)
};

#endif
