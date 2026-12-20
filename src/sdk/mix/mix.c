// Dolphin SDK: MIX (first functions of the drop).
// Source: doldecomp/dolsdk2004 src/mix/mix.c (CC0).
//
// Adapted for Crash Nitro Kart (GCNE7D): __MIXSetPan is global (static upstream),
// __MIXResetChannel is `static` and inlined into MIXInit, ASSERTLINE checks are
// dropped (release build). The data and the sound mode are referenced by retail
// symbol name (include/sdk/dolphin/__mix.h), not defined here.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Text: .text 0x8016B2C8..0x8016B44C (__MIXSetPan, MIXInit).
//
#include <dolphin/mix.h>

#include <dolphin/__mix.h>

static inline void __MIXResetChannel(MIXChannel* channel) {
    channel->mode = 0x50000000;
    channel->input = 0;
    channel->auxA = -0x3C0;
    channel->auxB = -0x3C0;
    channel->fader = 0;
    channel->pan = 0x40;
    channel->span = 0x7F;

    channel->v = channel->vL = channel->vR = channel->vS = channel->vAL =
        channel->vAR = channel->vAS = channel->vBL = channel->vBR = channel->vBS = 0;

    __MIXSetPan(channel);
}

void __MIXSetPan(MIXChannel* channel) {
    int pan, span;
    int ipan, ispan;

    pan = channel->pan;
    ipan = 127 - pan;
    span = channel->span;
    ispan = 127 - span;

    if (__MIXSoundMode == MIX_SOUND_MODE_DPL2) {
        channel->l = __MIX_DPL2_front[pan];
        channel->r = __MIX_DPL2_front[ipan];
        channel->f = __MIX_DPL2_front[ispan];
        channel->b = __MIX_DPL2_front[span];
        channel->l1 = __MIX_DPL2_rear[ipan];
        channel->r1 = __MIX_DPL2_rear[pan];
    } else {
        channel->l = __MIXPanTable[pan];
        channel->r = __MIXPanTable[ipan];
        channel->f = __MIXPanTable[ispan];
        channel->b = __MIXPanTable[span];
    }
}

void MIXInit(void) {
    int i;

    for (i = 0; i < 64; i++) {
        __MIXResetChannel(&__MIXChannel[i]);
    }

    __MIXDvdStreamAttenCurrent = 0;
    __MIXDvdStreamAttenUser = 0;
    __MIXSoundMode = MIX_SOUND_MODE_STEREO;
}
