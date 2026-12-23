// main unit .text 0x8017B194-0x8017B1EC
// Dolphin SDK OS exception glue: __OSDBIntegrator (the debugger integrator
// copied into lowmem), fn_8017B1B8 (a branch to the low-memory DB jump), and
// the exception-handler table accessors. Equivalent: the integrator and the
// jump need MSR/LR access, so those two are `asm` bodies as in OSCache.c.
#include "dolphin/os.h"

extern "C" {

// OSExceptionTable (local in the OSInit unit): the table is at 0x80003000
// and the pointer to it is stored at 0x8029787C.
#define OS_EXCEPTION_TABLE (*(void***)0x8029787C)

asm void __OSDBIntegrator(void) {
    nofralloc
    li r5, 0x40
    mflr r3
    stw r3, 0xc(r5)
    lwz r3, 0x8(r5)
    oris r3, r3, 0x8000
    mtlr r3
    li r3, 0x30
    mtmsr r3
    blr
}

asm void fn_8017B1B8(void) {
    nofralloc
    bla 0x60
}

void* __OSSetExceptionHandler(u8 exception, void* handler)
{
    void** slot = &OS_EXCEPTION_TABLE[exception];
    void* old = *slot;

    *slot = handler;
    return old;
}

void* __OSGetExceptionHandler(u8 exception)
{
    return OS_EXCEPTION_TABLE[exception];
}

} // extern "C"
