// Dolphin SDK: SI sampling rate (SISamplingRate).
// Source: doldecomp/dolsdk2004 src/si/SISamplingRate.c (CC0).
//
// Adaptations for Crash Nitro Kart (GCNE7D):
//   * includes use this tree's vendored mkdd headers (<dolphin/os.h>,
//     <dolphin/sipriv.h>, <dolphin/vi.h>, <dolphin/hw_regs.h>) instead of
//     the upstream <dolphin.h>/<dolphin/si.h>/"__os.h",
//   * ASSERTMSGLINE is a no-op in this release build (upstream drops it
//     when DEBUG is undefined); the vendored headers do not define it,
//   * XYNTSC[1] is {0x000F, 0x12} here, not {0x000E, 0x13} as in the 2004
//     upstream (verified against the retail .data bytes at 0x801FE810),
//   * the upstream `#if DEBUG` __SITestSamplingRate helper is absent from
//     our SDK drop (no such symbol in retail) and is not emitted.
//
// Build: mwcc GC/1.2.5n, SDK flags (see docs/SDK_TRANSFER.md).
// Verified: 2/2 functions byte-identical, .text 0x80085F14..0x8008601C;
// .data 0x801FE810..0x801FE8A8 (XYNTSC/XYPAL tables + OSReport string,
// 0x93 B of content padded to the 0x801FE8A8 symbol), .sbss 0x802975A8..0x802975B0
// (SamplingRate).

#include <dolphin/hw_regs.h>
#include <dolphin/os.h>
#include <dolphin/sipriv.h>
#include <dolphin/vi.h>

#ifndef ASSERTMSGLINE
#define ASSERTMSGLINE(line, cond, msg) ((void)0)
#endif

static u32 SamplingRate = 0;

typedef struct XY {
    u16 line;
    u8 count;
} XY;

static XY XYNTSC[12] = {
    {0x00F6, 0x02},
    {0x000F, 0x12},
    {0x001E, 0x09},
    {0x002C, 0x06},
    {0x0034, 0x05},
    {0x0041, 0x04},
    {0x0057, 0x03},
    {0x0057, 0x03},
    {0x0057, 0x03},
    {0x0083, 0x02},
    {0x0083, 0x02},
    {0x0083, 0x02},
};

static XY XYPAL[12] = {
    {0x0128, 0x02},
    {0x000F, 0x15},
    {0x001D, 0x0B},
    {0x002D, 0x07},
    {0x0034, 0x06},
    {0x003F, 0x05},
    {0x004E, 0x04},
    {0x0068, 0x03},
    {0x0068, 0x03},
    {0x0068, 0x03},
    {0x0068, 0x03},
    {0x009C, 0x02},
};

void SISetSamplingRate(u32 msec)
{
    XY *xy;
    BOOL progressive;
    BOOL enabled;

    ASSERTMSGLINE(377, 0 <= msec && msec <= 11, "SISetSamplingRate(): out of rage (0 <= msec <= 11)");
    if (msec > 11)
    {
        msec = 11;
    }
    enabled = OSDisableInterrupts();
    SamplingRate = msec;

    switch (VIGetTvFormat())
    {
    case VI_NTSC:
    case VI_MPAL:
    case VI_EURGB60:
        xy = XYNTSC;
        break;
    case VI_PAL:
        xy = XYPAL;
        break;
    default:
        OSReport("SISetSamplingRate: unknown TV format. Use default.");
        msec = 0;
        xy = XYNTSC;
        break;
    }

    progressive = __VIRegs[VI_CLOCK_SEL] & 1;
    SISetXY((progressive ? 2 : 1) * xy[msec].line, xy[msec].count);
    OSRestoreInterrupts(enabled);
}

void SIRefreshSamplingRate(void)
{
    SISetSamplingRate(SamplingRate);
}
