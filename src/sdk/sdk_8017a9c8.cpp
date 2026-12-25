// main unit .text 0x8017A9C8-0x8017AB9C
// Dolphin SDK: __AXGetCurrentProfile (AXProf), OSGetConsoleType, ClearArena,
// InquiryCallback (OS). Equivalent: written from the retail asm; not
// byte-matched. Globals of other units are referenced by their symbols.txt
// names; BootInfo, DriveInfo and __OSDeviceCode are file-local or lowmem
// there, so they are reached by address.
#include "dolphin/os.h"
#include "dolphin/ax.h"
#include "dolphin/__ax.h"
#include "dolphin/dvd.h"

extern "C" {

extern AXPROFILE* lbl_80297858; // profile table base
extern u32 lbl_8029785C;        // profile count
extern u32 lbl_80297860;        // current profile index
extern u32 lbl_80297864;        // profile table initialized flag
extern u16 DriveInfo[];          // DVDDriveInfo; [1] is deviceCode
extern u8* OSBootInfoPtr;        // BootInfo (lowmem pointer)
extern u32 __OSSavedRegionEnd;
extern u32 __OSSavedRegionStart;
extern u32 OSGetResetCode(void);
extern void* memset(void*, int, unsigned long);

// DriveInfo.deviceCode and __OSDeviceCode.
#define OS_DRIVE_DEVICE_CODE (DriveInfo[1])
#define OS_DEVICE_CODE (*(u16*)0x800030E6)

AXPROFILE* __AXGetCurrentProfile(void)
{
    AXPROFILE* profile;
    u32 cur;

    if (lbl_80297864 == 0) {
        return 0;
    }
    cur = lbl_80297860;
    profile = &lbl_80297858[cur];
    lbl_80297860 = cur + 1;
    lbl_80297860 = (cur + 1) % lbl_8029785C;
    return profile;
}

u32 OSGetConsoleType(void)
{
    u8* bi = OSBootInfoPtr;
    u32 type;

    if (bi != 0) {
        type = *(u32*)(bi + 0x2C);
        if (type != 0) {
            return type;
        }
    }
    return 0x10000002;
}

// Clears the arena except the region saved across a reset. The saved region
// (start, end) sits in lowmem at 0x812FDFF0 / 0x812FDFEC.
// Not static: OSInit (next unit) calls it.
void ClearArena(void)
{
    u32 start;
    u32 end;

    if (OSGetResetCode() != 0x80000000) {
        __OSSavedRegionStart = 0;
        __OSSavedRegionEnd = 0;
        memset(OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }

    start = *(u32*)0x812FDFF0;
    end = *(u32*)0x812FDFEC;
    __OSSavedRegionStart = start;
    __OSSavedRegionEnd = end;

    if (__OSSavedRegionStart == 0) {
        memset(OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
    } else if ((u32)OSGetArenaLo() < __OSSavedRegionStart) {
        if ((u32)OSGetArenaHi() <= __OSSavedRegionStart) {
            memset(OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        } else {
            memset(OSGetArenaLo(), 0, __OSSavedRegionStart - (u32)OSGetArenaLo());
            if ((u32)OSGetArenaHi() > __OSSavedRegionEnd) {
                memset((void*)__OSSavedRegionEnd, 0, (u32)OSGetArenaHi() - __OSSavedRegionEnd);
            }
        }
    }
}

void InquiryCallback(s32 result, DVDCommandBlock* block)
{
    if (block->state == 0) {
        OS_DEVICE_CODE = (u16)(0x8000 | OS_DRIVE_DEVICE_CODE);
    } else {
        OS_DEVICE_CODE = 1;
    }
}

} // extern "C"
