// Engine unit .text 0x8009F93C..0x8009F944: byte getter of the field at
// +0x30. Reconstructed from the retail disassembly. Flags: cflags_engine.

#include "ig/ig_types.h"

extern "C" igU8 fn_8009F93C(void* self) {
    return *(igU8*)((char*)self + 0x30);
}
