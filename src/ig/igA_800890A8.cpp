// Engine unit .text 0x800890A8..0x8008913C: mirror-id accessors and an angle
// to byte converter (4 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igF32 lbl_801E6EC8;
void fn_80086E74(void* self, igS16 value);
void fn_80086E7C(void* self);
}

/* Attribute field: id at +0xA, byte at +0x1C, mirror id at +0x1E, float at
 * +0x20. */
struct Field {
    igU8 _00[0xA];
    igS16 id;       // 0x0A
    igU8 _0C[0x1C - 0x0C];
    igU8 b1C;       // 0x1C
    igU8 _1D;
    igS16 mirror;   // 0x1E
    igF32 f20;      // 0x20
};

extern "C" void fn_800890A8(Field* self) {
    self->id = self->mirror;
}

extern "C" void fn_800890B4(Field* self, igS16 value) {
    self->mirror = value;
    fn_80086E74(self, value);
}

extern "C" void fn_800890D8(Field* self) {
    fn_80086E7C(self);
    fn_80086E74(self, self->mirror);
}

extern "C" void fn_80089110(Field* self) {
    self->b1C = (igU8)(lbl_801E6EC8 * self->f20);
}
