// Engine unit .text 0x800878E8..0x80087A28: registers four global objects (a
// default table from .rodata is copied first, then each slot is replaced by
// the global after its lazy initialiser) and hands each to fn_800878C4
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The retail code also copies the .rodata default table
// into the four stack slots before overwriting all of them; those dead stores
// are dropped here. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801E6EB8[4];
extern void* lbl_802396C8;
extern void* lbl_80239688;
extern void* lbl_802394E0;
extern void* lbl_80239530;
void fn_80058A54();
void fn_80098398();
void fn_80097C14();
void fn_8009157C();
void fn_80091F80();
void fn_800878C4(void* self, void* obj);
}

/* Lazy registration check: the global is created when it is missing or its
 * object flags (bit 2 of +0x24) are not set. */
#define ENSURE(g, init) \
    do { if (!(g) || !(*(igU32*)((char*)(g) + 0x24) & 4)) init(); } while (0)

extern "C" void fn_800878E8(void* self) {
    fn_80058A54();
    void* objs[4];
    ENSURE(lbl_802396C8, fn_80098398);
    objs[0] = lbl_802396C8;
    ENSURE(lbl_80239688, fn_80097C14);
    objs[1] = lbl_80239688;
    ENSURE(lbl_802394E0, fn_8009157C);
    objs[2] = lbl_802394E0;
    ENSURE(lbl_80239530, fn_80091F80);
    objs[3] = lbl_80239530;
    for (igS32 i = 0; i < 4; i++)
        fn_800878C4(self, objs[i]);
}
