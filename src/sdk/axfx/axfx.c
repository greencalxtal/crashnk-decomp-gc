// Dolphin SDK: AXFX allocator hooks (partial carve).
// Source: doldecomp/dolsdk2004 src/axfx/axfx.c (CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): this carve is
//     0x80193C3C..0x80193C98 = __AXFXAllocFunction, __AXFXFreeFunction,
//     AXFXSetHooks (the 2003 drop's axfx.o). The alloc/free hook pointers
//     themselves live in .sdata at 0x802974F8/0x802974FC, outside this carve.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
//
#include <dolphin/os.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>

void* __AXFXAllocFunction(u32 bytes) {
    return OSAlloc(bytes);
}

void __AXFXFreeFunction(void* p) {
    OSFree(p);
}

extern void* (*__AXFXAlloc)(u32);
extern void (*__AXFXFree)(void*);

void AXFXSetHooks(void* (*alloc)(u32), void (*free)(void*)) {
    __AXFXAlloc = alloc;
    __AXFXFree = free;
}
