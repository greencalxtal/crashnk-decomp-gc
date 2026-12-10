// Engine unit .text 0x8009EEB0..0x8009EEF4: two-step guarded flag update
// (1 function). Reconstructed from the retail disassembly: a signed-byte test
// of lbl_80239891 resets lbl_80239890, then an unsigned-byte test sets it.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern igS8 lbl_80239891;
extern igU8 lbl_80239890;
}

extern "C" void fn_8009EEB0() {
    if (lbl_80239891 == 0) {
        lbl_80239891 = 1;
        lbl_80239890 = 0;
    }
    if (lbl_80239890 == 0)
        lbl_80239890 = 1;
}
