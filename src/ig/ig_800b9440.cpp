// Engine unit .text 0x800B9440..0x800B94DC: fn_800B9440 registers a meta
// entry with three named fields and a callback at +0x34.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;

extern "C" {
extern void* lbl_8023A2A0;
extern char lbl_80208A28[];
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, void* name, s32 n);
extern void* fn_80056674(void* meta, s32 index);
extern void fn_80031D30(void* obj, void* name);
extern void fn_80056738(void* meta, void* a, void* b, void* c, s32 idx);
extern void fn_8001CBF4(void);
}

extern "C" void fn_800B9440(void) {
    char* base = lbl_80208A28;
    void* r29 = lbl_8023A2A0;
    s32 r28 = fn_80056B18(r29);
    fn_800566BC(r29, base + 0x14, 1);
    void* r31 = fn_80056674(r29, r28);
    fn_80031D30(r31, base + 0x30);
    *(void**)((char*)r31 + 0x34) = (void*)fn_8001CBF4;
    fn_80056738(r29, base + 0x24, base + 0x28, base + 0x2C, r28);
}
