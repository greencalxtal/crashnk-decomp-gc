// Engine unit .text 0x8006E9A4..0x8006EA1C: clears up to 0x40 registered
// slots, notifying each owner (1 function, equivalent in
// docs/EQUIVALENT.md).
#include "ig/ig_object.h"

// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern void* lbl_80233B7C[0x40];
}

extern "C" void fn_8006E9A4(void** arg0) {
    igU32 i = 0;
    while (i < 0x40) {
        if (lbl_80233B7C[i] != 0) {
            ((void (*)(void**, void*))((void**)*arg0)[0x80 / 4])(arg0, lbl_80233B7C[i]);
            lbl_80233B7C[i] = 0;
        }
        i++;
    }
}
