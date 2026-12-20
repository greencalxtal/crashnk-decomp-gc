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

    if (lbl_802975D0 == MIX_SOUND_MODE_DPL2) {
        channel->l = lbl_802254C0.dpl2Front[pan];
        channel->r = lbl_802254C0.dpl2Front[ipan];
        channel->f = lbl_802254C0.dpl2Front[ispan];
        channel->b = lbl_802254C0.dpl2Front[span];
        channel->l1 = lbl_802254C0.dpl2Rear[ipan];
        channel->r1 = lbl_802254C0.dpl2Rear[pan];
    } else {
        channel->l = lbl_802254C0.panTable[pan];
        channel->r = lbl_802254C0.panTable[ipan];
        channel->f = lbl_802254C0.panTable[ispan];
        channel->b = lbl_802254C0.panTable[span];
    }
}

void MIXInit(void) {
    int i;

    for (i = 0; i < 64; i++) {
        __MIXResetChannel(&lbl_802429E8[i]);
    }

    lbl_802975C8 = 0;
    lbl_802975CC = 0;
    lbl_802975D0 = MIX_SOUND_MODE_STEREO;
}
