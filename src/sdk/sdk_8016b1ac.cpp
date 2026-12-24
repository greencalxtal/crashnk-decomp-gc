// SDK unit .text 0x8016B1AC..0x8016B248: Dolphin db.c.

#include <dolphin/base/PPCArch.h>
#include <dolphin/os.h>

extern "C" {

struct DBInterface {
    u32 bPresent;
    u32 exceptionMask;
    void (*ExceptionDestination)(void);
    void* exceptionReturn;
};

extern DBInterface* __DBInterface;
extern int DBVerbose;
extern char lbl_802254A8[];
void OSDumpContext(void* context);
void __DBExceptionDestination(void);

void DBInit(void) {
    __DBInterface = (DBInterface*)0x80000040;
    __DBInterface->ExceptionDestination =
        (void (*)(void))((u32)__DBExceptionDestination + 0x80000000);
    DBVerbose = 1;
}

void __DBExceptionDestinationAux(void) {
    u32 pad[2]; // retail reserves 8 unused stack bytes
    void* context = (void*)(*(u32*)0xC0 + 0x80000000);
    OSReport(lbl_802254A8);
    OSDumpContext(context);
    PPCHalt();
}

asm void __DBExceptionDestination(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b __DBExceptionDestinationAux
}

int __DBIsExceptionMarked(u8 exception) {
    return __DBInterface->exceptionMask & (1 << exception);
}
}
