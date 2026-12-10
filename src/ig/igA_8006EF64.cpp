// Engine unit .text 0x8006EF64..0x8006F04C: fill a timing snapshot from the
// clock and the 0x40 registered slots (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
igS32 fn_8006F8C0(void* slot, void* out);
void* memset(void* dst, igS32 c, igU32 n);
extern void* lbl_80233B7C[0x40];
extern igS32 lbl_80233C7C;
extern igS32 lbl_801FCD60;
}

// r3 is the object (its vtable slot 0x30 returns the clock), r4 the output.
extern "C" void fn_8006EF64(void** self, char* out) {
    igS32 now = ((igS32 (*)(void*))(*(void***)self)[0x30 / 4])(self);
    if (now == -1)
        now = lbl_80233C7C;
    igU32 buf[4];
    memset(buf, 0, 0x10);
    for (igU32 i = 0; i < 0x40; ++i) {
        if (lbl_80233B7C[i] != 0)
            fn_8006F8C0(lbl_80233B7C[i], buf);
    }
    *(igS32*)(out + 0x00) = -1;
    *(igS32*)(out + 0x04) = now - lbl_801FCD60;
    *(igS32*)(out + 0x08) = lbl_80233C7C - lbl_801FCD60;
    *(igS32*)(out + 0x0C) = (igS32)(buf[3] << 12);
    *(igS32*)(out + 0x10) = (igS32)(buf[1] << 12);
    *(igS32*)(out + 0x14) = -1;
}
