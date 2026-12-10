// Engine unit .text 0x800AE9BC..0x800AE9C8: extracts the low 12 bits of the
// word at +0x34 and shifts them to bits 4..15 (rlwinm 4,16,27).
// Reconstructed from the retail disassembly. Flags: cflags_engine.

#include "ig/ig_types.h"

extern "C" igU32 fn_800AE9BC(void* self) {
    return (*(igU32*)((char*)self + 0x34) & 0xFFF) << 4;
}
