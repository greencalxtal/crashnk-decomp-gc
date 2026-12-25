// Dolphin SDK: OSReboot, retail .text 0x8017FCDC..0x80180038.
// Source: doldecomp/mkdd libs/dolphin/os (CC0), adapted to the Crash Nitro Kart image.
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <dolphin/os/OSBootInfo.h>
#include <dolphin/ai.h>

extern "C" {
void ICFlashInvalidate(void);
extern BOOL __OSIsGcam;
}

#define OS_BOOTROM_ADDR 0x81300000

// Struct for Apploader header (size 0x20).
typedef struct _ApploaderHeader {
    char date[16];  // _00
    u32 entry;      // _10
    u32 size;       // _14
    u32 rebootSize; // _18
    u32 reserved2;  // _1C
} ApploaderHeader;

ApploaderHeader lbl_8025D680 ATTRIBUTE_ALIGN(32);

// Defined by sdk/os/OSReset.c: saved region bounds and the DVD "prepared" flag.
extern "C" u32 lbl_802978E0;
extern "C" u32 lbl_802978E4;
extern "C" u32 lbl_802978E8[2];
#define SaveStart lbl_802978E0
#define SaveEnd lbl_802978E4
#define Prepared (*(volatile BOOL*)lbl_802978E8)

extern u32 UNK_817FFFF8 AT_ADDRESS(0x817FFFF8);
extern u32 UNK_817FFFFC AT_ADDRESS(0x817FFFFC);
extern u32 BOOT_REGION_START AT_ADDRESS(0x812FDFF0);
extern u32 BOOT_REGION_END AT_ADDRESS(0x812FDFEC);
extern u32 OS_RESET_CODE AT_ADDRESS(0x800030F0);
extern u8 OS_REBOOT_BOOL AT_ADDRESS(0x800030E2); // unknown function, set to true by __OSReboot

extern "C" void __OSDoHotReset(int);

inline void ReadApploader(OSTime time1) {
    if (DVDCheckDisk() == DVD_RESULT_GOOD || OSGetTime() - time1 > OS_TIMER_CLOCK) {
        __OSDoHotReset(UNK_817FFFFC);
    }
}

extern "C" {

// Jump to the loaded apploader (entry in r3).
asm void fn_8017FCDC(register void* entry) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    sync
    isync
    mtlr r3
    blr
#endif // clang-format on
}

void fn_8017FCEC(s32 result, DVDCommandBlock* block) { Prepared = TRUE; }

inline BOOL IsStreamEnabled(void) {
    if (DVDGetCurrentDiskID()->streaming) {
        return TRUE;
    }
    return FALSE;
}

void __OSReboot(u32 resetCode, u32 bootDol) {
    OSContext exceptionContext;
    OSTime time;
    DVDCommandBlock dvdCmd;
    DVDCommandBlock dvdCmd2;
    DVDCommandBlock dvdCmd3;
    u32 numBytes;
    u32 offset;

    OSDisableInterrupts();
    UNK_817FFFFC = 0;
    UNK_817FFFF8 = 0;
    OS_REBOOT_BOOL = TRUE;
    BOOT_REGION_START = (u32)SaveStart;
    BOOT_REGION_END = (u32)SaveEnd;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    DVDResume();
    Prepared = FALSE;
    __DVDPrepareResetAsync(fn_8017FCEC);
    __OSMaskInterrupts(~0x1F);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();

    time = OSGetTime();
    while (Prepared != TRUE) {
        ReadApploader(time);
    }

    if (!__OSIsGcam && IsStreamEnabled()) {
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        DVDCancelStreamAsync(&dvdCmd, NULL);
        time = OSGetTime();
        while (DVDGetCommandBlockStatus(&dvdCmd)) {
            ReadApploader(time);
        }
        AISetStreamPlayState(0);
    }

    DVDReadAbsAsyncPrio(&dvdCmd2, &lbl_8025D680, 32, 0x2440, NULL, 0);
    time = OSGetTime();
    while (DVDGetCommandBlockStatus(&dvdCmd2)) {
        ReadApploader(time);
    }

    offset = lbl_8025D680.size + 0x20;
    numBytes = OSRoundUp32B(lbl_8025D680.rebootSize);
    DVDReadAbsAsyncPrio(&dvdCmd3, (void*)(OS_BOOTROM_ADDR), numBytes, offset + 0x2440, NULL, 0);
    time = OSGetTime();
    while (DVDGetCommandBlockStatus(&dvdCmd3)) {
        ReadApploader(time);
    }

    ICInvalidateRange((void*)(OS_BOOTROM_ADDR), numBytes);
    OSDisableInterrupts();
    ICFlashInvalidate();
    fn_8017FCDC((void*)OS_BOOTROM_ADDR);
}

}
