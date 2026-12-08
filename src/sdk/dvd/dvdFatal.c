// Dolphin SDK: dvdFatal.
// Source: doldecomp/mkdd libs/dolphin/dvd/dvdFatal.c (CC0).
//
// Adapted for Crash Nitro Kart (GCNE7D): only __DVDPrintFatalMessage is linked; the
//     message tables, ShowMessage and DVDSetAutoFatalMessaging are absent.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: every function byte-identical, .text 0x80171D68..0x80171D98.
// Data: .sbss 0x80297688..0x8029768C
//
#include "dolphin/dvd.h"
#include "dolphin/os.h"

void __DVDPrintFatalMessage(void);

static void (*FatalFunc)(void);

void __DVDPrintFatalMessage(void)
{
    if (!FatalFunc)
    {
        return;
    }
    FatalFunc();
}
