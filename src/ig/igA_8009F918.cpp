// Engine unit .text 0x8009F918..0x8009F934: 16-bit accessors of the field at
// +0x24 (getter, and a setter that ignores values >= 4). Reconstructed from
// the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" igU16 fn_8009F918(void* self) {
    return *(igU16*)((char*)self + 0x24);
}

extern "C" void fn_8009F920(void* self, igU16 value) {
    if (value < 4)
        *(igU16*)((char*)self + 0x24) = value;
}
