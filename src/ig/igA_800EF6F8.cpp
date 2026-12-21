// Engine unit .text 0x800EF6F8..0x800EF700: one function, fn_800EF6F8.
// Reconstructed from the retail disassembly (lbz r3,0x31(r3); blr): it
// returns the unsigned byte at +0x31 of arg0. The owner type and the field's
// name are unknown, so arg0 is a plain void* and the byte is igU8.

#include "ig/ig_types.h"

extern "C" igU8 fn_800EF6F8(void* self) {
    return *((igU8*)self + 0x31);
}
