// Engine unit .text 0x8009869C..0x8009876C: four accessors of one object's
// 0x14 word and 0xC/0x10 pair: a truncated store to 0xA, a refresh that
// forwards the sign-extended value, a setter, and a copier that exchanges the
// pair through a virtual slot 0x24C (4 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_80086E7C(void*);
void fn_80086E74(void*, int);
}

struct Self {
    igU8 _00[0x0A];
    igU16 f0A;  // 0x0A
    igS32 f0C;  // 0x0C
    igS32 f10;  // 0x10
    igS32 f14;  // 0x14
};

extern "C" void fn_8009869C(Self* self) {
    self->f0A = (igU16)self->f14;
}

extern "C" void fn_800986A8(Self* self) {
    fn_80086E7C(self);
    fn_80086E74(self, (short)self->f14);
}

extern "C" void fn_800986E4(Self* self, int value) {
    self->f14 = (short)value;
    fn_80086E74(self, value);
}

extern "C" void fn_8009870C(Self* self, void* object) {
    igS32 a = self->f0C;
    igS32 b;
    (*(void (**)(void*, igS32, igS32*, igS32*))(*(char**)object + 0x24C))(object, self->f14, &a, &b);
    self->f0C = a;
    self->f10 = b;
}
