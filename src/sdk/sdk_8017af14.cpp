// main unit .text 0x8017AF14-0x8017B194
// Dolphin SDK OSExceptionInit: copies the exception vector stub into lowmem
// for each exception (with its number patched into the stub), installs the
// debugger integrator on first boot, and fills the default exception handlers.
// Equivalent: written from the retail asm. The locations table sits at
// lbl_8022A424 + 0xF0.
#include "dolphin/os.h"
#include "dolphin/db.h"
#include "dolphin/ax.h"

extern "C" {

extern u32 lbl_8022A424[]; // OS.c .data; exception vector offsets at +0xF0
extern u32* BI2DebugFlag;
extern void** OSExceptionTable;
extern u8 __OSEVStart[];
extern u8 __OSEVEnd[];
extern u32 __OSEVSetNumber[];
// Retail labels __OSDBINTSTART / __OSDBINTEND / __OSDBJUMPEND are the starts of
// these three functions (sdk_8017b194.cpp); C can only name the functions.
extern void __OSDBIntegrator(void);
extern void fn_8017B1B8(void);
extern u8 __DBVECTOR[];
extern void OSDefaultExceptionHandler(void);
extern s32 __DBIsExceptionMarked(__OSException exception);
extern void* memcpy(void*, const void*, unsigned long);
extern void DCFlushRangeNoSync(void* addr, u32 nBytes);
extern void ICInvalidateRange(void* addr, u32 nBytes);
extern void* __OSSetExceptionHandler(u8 exception, void* handler);

#define __OSDBINTSTART ((u8*)__OSDBIntegrator)
#define __OSDBINTEND ((u8*)fn_8017B1B8)
#define __OSDBJUMPEND ((u8*)__OSSetExceptionHandler)

#define OS_DBJUMP_POINT ((void*)0x80000060)
#define OS_EXCEPTION_LOCATIONS (&lbl_8022A424[0xF0 / 4])
#define OS_SYNC() asm { sync }

// Retail has the peephole pass off here (an asm function precedes it in OS.c).
#pragma peephole off
void OSExceptionInit(void)
{
    __OSException exception;
    void* destAddr;
    u32 dbSize;
    u32 jumpSize;
    u32* opCodeAddr = __OSEVSetNumber;
    u32 oldOpCode = *opCodeAddr;
    u8* handlerStart = __OSEVStart;
    u32 handlerSize = (u32)(__OSEVEnd - __OSEVStart);

    // First boot only: lowmem at 0x80000060 is still zero.
    destAddr = OS_DBJUMP_POINT;
    if (*(u32*)destAddr == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        dbSize = (u32)(__OSDBINTEND - __OSDBINTSTART);
        memcpy(destAddr, __OSDBINTSTART, dbSize);
        DCFlushRangeNoSync(destAddr, dbSize);
        OS_SYNC();
        ICInvalidateRange(destAddr, dbSize);
    }

    jumpSize = (u32)(__OSDBJUMPEND - __OSDBINTEND);
    for (exception = 0; exception < __OS_EXCEPTION_MAX; exception++) {
        if (BI2DebugFlag != 0 && *BI2DebugFlag >= 2 && __DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }

        *opCodeAddr = oldOpCode | exception;

        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exception);
            memcpy(__DBVECTOR, __OSDBINTEND, jumpSize);
        } else {
            u32* ops = (u32*)__DBVECTOR;
            u32 cb;

            for (cb = 0; cb < jumpSize; cb += sizeof(u32)) {
                *ops++ = 0x60000000;
            }
        }

        destAddr = (void*)(OS_EXCEPTION_LOCATIONS[(u32)exception] + 0x80000000u);
        memcpy(destAddr, handlerStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        OS_SYNC();
        ICInvalidateRange(destAddr, handlerSize);
    }

    OSExceptionTable = (void**)0x80003000;

    for (exception = 0; exception < __OS_EXCEPTION_MAX; exception++) {
        __OSSetExceptionHandler(exception, (void*)OSDefaultExceptionHandler);
    }

    // Put the original opcode back so an application restart can reuse the text.
    *opCodeAddr = oldOpCode;

    DBPrintf("Exceptions initialized...\n");
}

} // extern "C"
