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

extern int __MIXPanTable[128];
extern s16 __MIX_DPL2_front[128];
extern s16 __MIX_DPL2_rear[128];
extern MIXChannel __MIXChannel[64];
extern int __MIXDvdStreamAttenCurrent;
extern int __MIXDvdStreamAttenUser;
extern u32 __MIXSoundMode;

void __MIXSetPan(MIXChannel* channel);

#ifdef __cplusplus
}
#endif

#endif // _DOLPHIN_MIX_INTERNAL_H_
