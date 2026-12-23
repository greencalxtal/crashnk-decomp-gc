// main unit .text 0x8017AF14-0x8017B194
// Dolphin SDK OSExceptionInit: copies the exception vector stub into lowmem
// for each exception (with its number patched into the stub), installs the
// debugger integrator on first boot, and fills the default exception handlers.
// Equivalent: written from the retail asm. The locations table sits in the
// data at 0x8022A514 (no symbols.txt name) and is read by address.
#include "dolphin/os.h"
#include "dolphin/db.h"
#include "dolphin/ax.h"

extern "C" {

extern u8 __OSEVStart[];
extern u8 __OSEVEnd[];
extern u32 __OSEVSetNumber[];
// Retail labels __OSDBINTSTART / __OSDBINTEND / __OSDBJUMPEND are the starts of
// these three functions (sdk_8017b194.cpp); C can only name the functions.
extern void __OSDBIntegrator(void);
extern void fn_8017B1B8(void);
extern u8 __DBVECTOR[];
extern void OSDefaultExceptionHandler(void);
extern s32 __DBIsExceptionMarked(s32 exception);
extern void* memcpy(void*, const void*, unsigned long);
extern void DCFlushRangeNoSync(void* addr, u32 nBytes);
extern void ICInvalidateRange(void* addr, u32 nBytes);
extern void* __OSSetExceptionHandler(u8 exception, void* handler);

#define __OSDBINTSTART ((u8*)__OSDBIntegrator)
#define __OSDBINTEND ((u8*)fn_8017B1B8)
#define __OSDBJUMPEND ((u8*)__OSSetExceptionHandler)

#define OS_EXCEPTION_COUNT 16
#define OS_DBJUMP_POINT ((u8*)0x80000060)
#define OS_BI2_DEBUG_FLAG (*(u32**)0x8029786C)
#define OS_EXCEPTION_TABLE_PTR (*(void**)0x8029787C)
#define OS_EXCEPTION_LOCATIONS ((u32*)0x8022A514)
#define OS_SYNC() asm { sync }

void OSExceptionInit(void)
{
    u32 exc;
    u32* opCodeAddr = __OSEVSetNumber;
    u32 oldOpCode = *opCodeAddr;
    u8* handlerStart = __OSEVStart;
    u32 handlerSize = (u32)(__OSEVEnd - __OSEVStart);
    u8* destAddr;
    u32 dbSize = (u32)(__OSDBINTEND - __OSDBINTSTART);
    u32 jumpSize = (u32)(__OSDBJUMPEND - __OSDBINTEND);
    u32* ops;
    u32 cb;

    // First boot only: lowmem at 0x80000060 is still zero.
    if (*(u32*)OS_DBJUMP_POINT == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        memcpy(OS_DBJUMP_POINT, __OSDBINTSTART, dbSize);
        DCFlushRangeNoSync(OS_DBJUMP_POINT, dbSize);
        OS_SYNC();
        ICInvalidateRange(OS_DBJUMP_POINT, dbSize);
    }

    for (exc = 0; exc < OS_EXCEPTION_COUNT; exc++) {
        u32* flag = OS_BI2_DEBUG_FLAG;

        if (flag != 0 && *flag >= 2 && __DBIsExceptionMarked(exc)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exc);
            continue;
        }

        *opCodeAddr = oldOpCode | exc;

        if (__DBIsExceptionMarked(exc)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exc);
            memcpy(__DBVECTOR, __OSDBINTEND, jumpSize);
        } else {
            ops = (u32*)__DBVECTOR;
            for (cb = 0; cb < jumpSize; cb += 4) {
                *ops++ = 0x60000000;
            }
        }

        destAddr = (u8*)(OS_EXCEPTION_LOCATIONS[exc] + 0x80000000u);
        memcpy(destAddr, handlerStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        OS_SYNC();
        ICInvalidateRange(destAddr, handlerSize);
    }

    OS_EXCEPTION_TABLE_PTR = (void*)0x80003000;

    for (exc = 0; exc < OS_EXCEPTION_COUNT; exc++) {
        __OSSetExceptionHandler((u8)exc, (void*)OSDefaultExceptionHandler);
    }

    // Put the original opcode back so an application restart can reuse the text.
    *opCodeAddr = oldOpCode;

    DBPrintf("Exceptions initialized...\n");
}

} // extern "C"
