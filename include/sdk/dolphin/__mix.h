// Dolphin SDK: MIX private header (upstream src/mix/mix.c file-scope data).
// Source: doldecomp/dolsdk2004 src/mix/mix.c (CC0), adapted.
//
// The MIX data and state live in auto-carved DOL objects that no unit owns yet,
// so they are referenced here by their retail symbol names (config/GCNE7D/symbols.txt).
// The upstream names are in the comments.
//
#ifndef _DOLPHIN_MIX_INTERNAL_H_
#define _DOLPHIN_MIX_INTERNAL_H_

#include <dolphin/mix.h>

#ifdef __cplusplus
extern "C" {
#endif

// .data at 0x802254C0 (object size 0xBC0). Layout checked against the retail
// offsets used by __MIXSetPan: panTable at +0x78C, dpl2Front at +0x98C,
// dpl2Rear at +0xA8C.
typedef struct MIXData {
    /* 0x000 */ u16 volumeTable[965];   // __MIXVolumeTable
    /* 0x78C */ int panTable[128];      // __MIXPanTable
    /* 0x98C */ s16 dpl2Front[128];     // __MIX_DPL2_front
    /* 0xA8C */ s16 dpl2Rear[128];      // __MIX_DPL2_rear
    /* 0xB8C */ u8 aiVolumeTable[50];   // __MIXAIVolumeTable
} MIXData;

extern MIXData lbl_802254C0;

// .bss at 0x802429E8 (64 channels, 0x1800 bytes).
extern MIXChannel lbl_802429E8[64];   // __MIXChannel

// .sbss at 0x802975C8..0x802975D8.
extern int lbl_802975C8;              // __MIXDvdStreamAttenCurrent
extern int lbl_802975CC;              // __MIXDvdStreamAttenUser
extern u32 lbl_802975D0;              // __MIXSoundMode

void __MIXSetPan(MIXChannel* channel);

#ifdef __cplusplus
}
#endif

#endif // _DOLPHIN_MIX_INTERNAL_H_
