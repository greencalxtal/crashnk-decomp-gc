// main unit .text 0x8017A668-0x8017A9C8
// Dolphin SDK AXVPB voice setters: AXSetVoiceSrcType, AXSetVoiceState,
// AXSetVoiceAddr, AXSetVoiceSrc, AXSetVoiceSrcRatio. Equivalent: the same
// stores as the retail asm, without the SDK's debug asserts (release build).
#include "dolphin/os.h"
#include "dolphin/ax.h"
#include "dolphin/__ax.h"

extern "C" {

void AXSetVoiceSrcType(AXVPB* p, u32 type)
{
    BOOL old;
    AXPB* ppb;

    old = OSDisableInterrupts();
    ppb = &p->pb;
    switch (type) {
    case AX_SRC_TYPE_NONE:
        ppb->srcSelect = 2;
        break;
    case AX_SRC_TYPE_LINEAR:
        ppb->srcSelect = 1;
        break;
    case AX_SRC_TYPE_4TAP_8K:
        ppb->srcSelect = 0;
        ppb->coefSelect = 0;
        break;
    case AX_SRC_TYPE_4TAP_12K:
        ppb->srcSelect = 0;
        ppb->coefSelect = 1;
        break;
    case AX_SRC_TYPE_4TAP_16K:
        ppb->srcSelect = 0;
        ppb->coefSelect = 2;
        break;
    }
    p->sync |= AX_SYNC_FLAG_COPYSELECT;
    OSRestoreInterrupts(old);
}

void AXSetVoiceState(AXVPB* p, u16 state)
{
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.state = state;
    p->sync |= AX_SYNC_FLAG_COPYSTATE;
    if (state == 0) {
        p->depop = 1;
    }
    OSRestoreInterrupts(old);
}

void AXSetVoiceAddr(AXVPB* p, AXPBADDR* addr)
{
    BOOL old;
    u32* dst;
    u32* src;

    dst = (u32*)&p->pb.addr;
    src = (u32*)addr;

    old = OSDisableInterrupts();
    // The 16-byte AXPBADDR copy: four words.
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src;

    // Formats 10 and 25 clear the ADPCM block and set one word at +0x30
    // (0x08000000 or 0x01000000). Other formats keep it.
    switch (addr->format) {
    case 10:
        *dst++ = 0; *dst++ = 0; *dst++ = 0; *dst++ = 0;
        *dst++ = 0; *dst++ = 0; *dst++ = 0; *dst++ = 0;
        *dst++ = 0x08000000;
        *dst++ = 0;
        break;
    case 25:
        *dst++ = 0; *dst++ = 0; *dst++ = 0; *dst++ = 0;
        *dst++ = 0; *dst++ = 0; *dst++ = 0; *dst++ = 0;
        *dst++ = 0x01000000;
        *dst++ = 0;
        break;
    default:
        break;
    }

    p->sync &= ~(AX_SYNC_FLAG_COPYLOOP | AX_SYNC_FLAG_COPYLOOPADDR | AX_SYNC_FLAG_COPYENDADDR | AX_SYNC_FLAG_COPYCURADDR);
    p->sync |= (AX_SYNC_FLAG_COPYADDR | AX_SYNC_FLAG_COPYADPCM);
    OSRestoreInterrupts(old);
}

void AXSetVoiceSrc(AXVPB* p, AXPBSRC* src_)
{
    BOOL old;
    u16* dst;
    u16* src;

    dst = (u16*)&p->pb.src;
    src = (u16*)src_;

    old = OSDisableInterrupts();
    // AXPBSRC is seven halfwords.
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;

    p->sync &= ~AX_SYNC_FLAG_COPYRATIO;
    p->sync |= AX_SYNC_FLAG_COPYSRC;
    OSRestoreInterrupts(old);
}

void AXSetVoiceSrcRatio(AXVPB* p, float ratio)
{
    u32 r;
    BOOL old;

    old = OSDisableInterrupts();
    r = (u32)(65536.0f * ratio);
    if (r > 0x40000) {
        r = 0x40000;
    }
    p->pb.src.ratioHi = (u16)(r >> 16);
    p->pb.src.ratioLo = (u16)r;
    p->sync |= AX_SYNC_FLAG_COPYRATIO;
    OSRestoreInterrupts(old);
}

} // extern "C"
