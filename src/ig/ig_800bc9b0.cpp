// Engine unit .text 0x800BC9B0..0x800BC9DC: fn_800BC9B0, returns fn_800B95F0 over
// the 0x18-entry table lbl_8023A318.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern char lbl_8023A318[];
igS32 fn_800B95F0(const char* tbl, igS32 n);
}

extern "C" igS32 fn_800BC9B0() {
    return fn_800B95F0(lbl_8023A318, 0x18);
}
