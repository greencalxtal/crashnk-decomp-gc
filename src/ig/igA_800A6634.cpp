// Engine unit .text 0x800A6634..0x800A66F8: two lazy-init guards - one runs the
// audio/engine init chain once, the other creates an 8-byte object through
// fn_80054328 and caches it (2 functions). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS8 s8;
typedef igU8 u8;

extern "C" {
extern s8 lbl_802399E1;
extern u8 lbl_802399E0;
extern void* lbl_802399E8;
extern u8 lbl_802074D8;
extern void fn_800AFEDC();
extern void fn_800AFA98();
extern void fn_800A66F8();
extern void* fn_80054328(void* a, void* b, void* c, int size);
}

extern "C" void fn_800A6634() {
    if (!lbl_802399E1) {
        lbl_802399E0 = 0;
        lbl_802399E1 = 1;
    }
    if (!lbl_802399E0) {
        lbl_802399E0 = 1;
        fn_800AFEDC();
        fn_800AFA98();
        fn_800A66F8();
    }
}

extern "C" void* fn_800A669C() {
    u8* base = &lbl_802074D8;
    if (!lbl_802399E8)
        lbl_802399E8 = fn_80054328(base + 0x140, base + 0x100, base + 0x120, 8);
    return lbl_802399E8;
}
