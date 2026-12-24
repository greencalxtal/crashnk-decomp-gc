// Engine unit .text 0x800F2024..0x800F2080 (fn_800F2024): returns the value
// cached in lbl_8023E6D8, creating it on first use with fn_80054328 over three
// strings of lbl_80214258 and the length 4.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern char lbl_80214258[];
extern igU32 lbl_8023E6D8;
igU32 fn_80054328(void* a, void* b, void* c, igS32 n);
}

extern "C" igU32 fn_800F2024(void) {
    char* d = lbl_80214258;
    if (lbl_8023E6D8 == 0)
        lbl_8023E6D8 = fn_80054328(d + 0x54, d + 0x34, d + 0x44, 4);
    return lbl_8023E6D8;
}
