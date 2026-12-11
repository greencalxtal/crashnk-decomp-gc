// Engine unit .text 0x800B4F88..0x800B4F90: member accessor (retail
// fn_800B4F88, 1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

// Returns the pointer to the +0x1C member.
extern "C" void* fn_800B4F88(void* self) {
    return (char*)self + 0x1C;
}
