// Engine unit .text 0x800A9084..0x800A9090: extracts the low 10 bits of the
// word at +0x34 and shifts them to bits 6..15 (rlwinm 6,16,25).
// Reconstructed from the retail disassembly. Flags: cflags_engine.

#include "ig/ig_types.h"

extern "C" igU32 fn_800A9084(void* self) {
    return (*(igU32*)((char*)self + 0x34) & 0x3FF) << 6;
}
