// Dolphin SDK: MIX public header (upstream include/dolphin/mix.h, dolsdk2004).
// Source: doldecomp/dolsdk2004 include/dolphin/mix.h (CC0). Only the parts the
// units in src/sdk/mix use are kept; the rest of the MIX API is added with them.
//
// Lives under include/sdk so the src/sdk units can include it as <dolphin/mix.h>.
//
#ifndef _DOLPHIN_MIX_H_
#define _DOLPHIN_MIX_H_

#include <dolphin/types.h>
#include <dolphin/ax.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MIX_SOUND_MODE_MONO 0
#define MIX_SOUND_MODE_STEREO 1
#define MIX_SOUND_MODE_SURROUND 2
#define MIX_SOUND_MODE_DPL2 3

// One MIX channel, 0x60 bytes. Stride of lbl_802429E8[] (64 entries).
typedef struct MIXChannel {
    /* 0x00 */ AXVPB* axvpb;
    /* 0x04 */ u32 mode;
    /* 0x08 */ int input;
    /* 0x0C */ int auxA;
    /* 0x10 */ int auxB;
    /* 0x14 */ int pan;
    /* 0x18 */ int span;
    /* 0x1C */ int fader;
    /* 0x20 */ int l;
    /* 0x24 */ int r;
    /* 0x28 */ int f;
    /* 0x2C */ int b;
    /* 0x30 */ int l1;
    /* 0x34 */ int r1;
    /* 0x38 */ u16 v;
    /* 0x3A */ u16 v1;
    /* 0x3C */ u16 vL;
    /* 0x3E */ u16 vL1;
    /* 0x40 */ u16 vR;
    /* 0x42 */ u16 vR1;
    /* 0x44 */ u16 vS;
    /* 0x46 */ u16 vS1;
    /* 0x48 */ u16 vAL;
    /* 0x4A */ u16 vAL1;
    /* 0x4C */ u16 vAR;
    /* 0x4E */ u16 vAR1;
    /* 0x50 */ u16 vAS;
    /* 0x52 */ u16 vAS1;
    /* 0x54 */ u16 vBL;
    /* 0x56 */ u16 vBL1;
    /* 0x58 */ u16 vBR;
    /* 0x5A */ u16 vBR1;
    /* 0x5C */ u16 vBS;
    /* 0x5E */ u16 vBS1;
} MIXChannel;

void MIXInit(void);
void MIXQuit(void);
void MIXSetSoundMode(u32 mode);
u32 MIXGetSoundMode(void);

#ifdef __cplusplus
}
#endif

#endif // _DOLPHIN_MIX_H_
