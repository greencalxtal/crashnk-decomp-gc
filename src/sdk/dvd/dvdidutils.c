// Dolphin SDK: dvdidutils.
// Source: doldecomp/mkdd libs/dolphin/dvd/dvdidutils.c (CC0).
//
// Used unchanged for Crash Nitro Kart (GCNE7D).
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: every function byte-identical, .text 0x80171C70..0x80171D68.
//
#include <dolphin/dvd.h>
#include <dolphin/hw_regs.h>

#include <string.h>

BOOL DVDCompareDiskID(DVDDiskID *id1, DVDDiskID *id2)
{

    if (id1->gameName[0] && id2->gameName[0] && strncmp(&id1->gameName[0], &id2->gameName[0], 4))
    {
        return FALSE;
    }

    if (!id1->company[0] || !id2->company[0] || strncmp(&id1->company[0], &id2->company[0], 2))
    {
        return FALSE;
    }

    if (id1->diskNumber != 0xff && id2->diskNumber != 0xff && id1->diskNumber != id2->diskNumber)
    {
        return FALSE;
    }

    if (id1->gameVersion != 0xff && id2->gameVersion != 0xff &&
        id1->gameVersion != id2->gameVersion)
    {
        return FALSE;
    }

    return TRUE;
}
