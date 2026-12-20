// Dolphin SDK: OSReset (reset-switch callback and reset-button state).
// Retail range 0x80180510..0x8018081C: OSSetResetCallback and fn_80180584
// (reset-button state machine, polled from the reset SW interrupt path).
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Data: .sbss 0x802978E0..0x80297918. The slots 8E0..8F8, 8FC, 900, 910 and
// 914 are read by the auto object (OSRegisterResetFunction, OSResetSystem,
// __OSReboot), so they are global and laid out in retail order.
#include <dolphin/os.h>
#include <dolphin/os/OSPriv.h>

extern OSTime __OSStartTime;

u32 lbl_802978E0;
u32 lbl_802978E4;
u32 lbl_802978E8[2];
void* ResetFunctionQueue_802978F0[2];
OSResetCallback lbl_802978F8;
BOOL lbl_802978FC;
u32 lbl_80297900[2];
u32 lbl_80297908; // press stamp, high word
u32 lbl_8029790C; // press stamp, low word
u32 lbl_80297910; // release stamp, high word
u32 lbl_80297914; // release stamp, low word

static OSTime GetStamp(u32 hi, u32 lo) { return ((OSTime)hi << 32) | lo; }

static void SetStamp(u32* hi, u32* lo, OSTime t) {
    *hi = (u32)((u64)t >> 32);
    *lo = (u32)t;
}

OSResetCallback OSSetResetCallback(OSResetCallback callback) {
    BOOL enabled;
    OSResetCallback old;

    enabled = OSDisableInterrupts();
    old = lbl_802978F8;
    lbl_802978F8 = callback;
    if (callback) {
        *(volatile u32*)0xCC003000 = 2;
        __OSUnmaskInterrupts(0x200);
    } else {
        __OSMaskInterrupts(0x200);
    }
    OSRestoreInterrupts(enabled);
    return old;
}

// Reset-button poll. Two stamps (press, release) and the lbl_802978FC latch
// carry the state across polls; the result is also kept in lbl_80297900. The
// tail uses the boot flag byte at 0x800030E3 (6 bits, in minutes * 60 s after
// __OSStartTime) and reports whether the elapsed half-periods are even.
BOOL fn_80180584(void) {
    BOOL enabled;
    OSTime now;
    OSTime t;
    OSTime press;
    u32 busClock;
    u32 tbFreq;
    u32 thresh;
    u32 flags;
    BOOL result;

    enabled = OSDisableInterrupts();
    now = __OSGetSystemTime();

    if (*(volatile u32*)0xCC003000 & 0x10000) {
        // button held
        if (lbl_802978FC) {
            lbl_802978FC = 0;
            result = lbl_80297900[0];
            if (result) {
                SetStamp(&lbl_80297908, &lbl_8029790C, now);
            } else {
                lbl_80297908 = 0;
                lbl_8029790C = 0;
            }
        } else {
            press = GetStamp(lbl_80297908, lbl_8029790C);
            if (press != 0) {
                busClock = *(volatile u32*)0x800000F8;
                tbFreq = busClock >> 2;
                thresh = ((u32)((0x10624DD3ULL * tbFreq) >> 32) >> 6) * 40;
                t = now - press;
                if (t < (OSTime)thresh) {
                    result = 1;
                } else {
                    lbl_80297908 = 0;
                    lbl_8029790C = 0;
                    result = 0;
                }
            } else {
                result = 0;
            }
        }
    } else {
        if (!lbl_802978FC) {
            lbl_802978FC = 1;
            press = GetStamp(lbl_80297908, lbl_8029790C);
            result = (press != 0);
            SetStamp(&lbl_80297910, &lbl_80297914, now);
        } else {
            press = GetStamp(lbl_80297908, lbl_8029790C);
            if (press != 0) {
                result = 1;
            } else {
                busClock = *(volatile u32*)0x800000F8;
                tbFreq = busClock >> 2;
                thresh = ((u32)((0x431BDE83ULL * tbFreq) >> 32) >> 15) * 100;
                thresh >>= 3;
                t = now - GetStamp(lbl_80297910, lbl_80297914);
                result = (t > (OSTime)thresh);
            }
        }
    }

    lbl_80297900[0] = result;

    flags = *(volatile u8*)0x800030E3 & 0x3F;
    if (flags) {
        OSTime start;
        busClock = *(volatile u32*)0x800000F8;
        tbFreq = busClock >> 2;
        start = __OSStartTime + (OSTime)(flags * 60) * tbFreq;
        if (now > start) {
            t = (now - start) / (OSTime)tbFreq;
            result = ((u32)(t / 2) & 1) == 0;
        }
    }

    OSRestoreInterrupts(enabled);
    return result;
}
