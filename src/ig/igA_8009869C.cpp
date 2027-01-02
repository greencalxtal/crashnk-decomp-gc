// Engine unit .text 0x8009869C..0x8009876C: four accessors of one object's
// 0x14 word and 0xC/0x10 pair: a truncated store to 0xA, a refresh that
// forwards the sign-extended value, a setter, and a copier that exchanges the
// pair through a virtual slot 0x24C (4 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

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
    struct VCall {  // slot 0x24C = 8 + 4 * 145 dummies
    IG_MWCC_VT_HEADER();
        virtual void d008(); virtual void d00c(); virtual void d010(); virtual void d014(); virtual void d018(); virtual void d01c(); virtual void d020(); virtual void d024(); virtual void d028(); virtual void d02c(); virtual void d030(); virtual void d034(); virtual void d038(); virtual void d03c(); virtual void d040(); virtual void d044(); virtual void d048(); virtual void d04c(); virtual void d050(); virtual void d054(); virtual void d058(); virtual void d05c(); virtual void d060(); virtual void d064(); virtual void d068(); virtual void d06c(); virtual void d070(); virtual void d074(); virtual void d078(); virtual void d07c(); virtual void d080(); virtual void d084(); virtual void d088(); virtual void d08c(); virtual void d090(); virtual void d094(); virtual void d098(); virtual void d09c(); virtual void d0a0(); virtual void d0a4(); virtual void d0a8(); virtual void d0ac(); virtual void d0b0(); virtual void d0b4(); virtual void d0b8(); virtual void d0bc(); virtual void d0c0(); virtual void d0c4(); virtual void d0c8(); virtual void d0cc(); virtual void d0d0(); virtual void d0d4(); virtual void d0d8(); virtual void d0dc(); virtual void d0e0(); virtual void d0e4(); virtual void d0e8(); virtual void d0ec(); virtual void d0f0(); virtual void d0f4(); virtual void d0f8(); virtual void d0fc(); virtual void d100(); virtual void d104(); virtual void d108(); virtual void d10c(); virtual void d110(); virtual void d114(); virtual void d118(); virtual void d11c(); virtual void d120(); virtual void d124(); virtual void d128(); virtual void d12c(); virtual void d130(); virtual void d134(); virtual void d138(); virtual void d13c(); virtual void d140(); virtual void d144(); virtual void d148(); virtual void d14c(); virtual void d150(); virtual void d154(); virtual void d158(); virtual void d15c(); virtual void d160(); virtual void d164(); virtual void d168(); virtual void d16c(); virtual void d170(); virtual void d174(); virtual void d178(); virtual void d17c(); virtual void d180(); virtual void d184(); virtual void d188(); virtual void d18c(); virtual void d190(); virtual void d194(); virtual void d198(); virtual void d19c(); virtual void d1a0(); virtual void d1a4(); virtual void d1a8(); virtual void d1ac(); virtual void d1b0(); virtual void d1b4(); virtual void d1b8(); virtual void d1bc(); virtual void d1c0(); virtual void d1c4(); virtual void d1c8(); virtual void d1cc(); virtual void d1d0(); virtual void d1d4(); virtual void d1d8(); virtual void d1dc(); virtual void d1e0(); virtual void d1e4(); virtual void d1e8(); virtual void d1ec(); virtual void d1f0(); virtual void d1f4(); virtual void d1f8(); virtual void d1fc(); virtual void d200(); virtual void d204(); virtual void d208(); virtual void d20c(); virtual void d210(); virtual void d214(); virtual void d218(); virtual void d21c(); virtual void d220(); virtual void d224(); virtual void d228(); virtual void d22c(); virtual void d230(); virtual void d234(); virtual void d238(); virtual void d23c(); virtual void d240(); virtual void d244(); virtual void d248();
        virtual void call(igS32 v, igS32* x, igS32* y);
    };
    ((VCall*)object)->call(self->f14, &a, &b);
    self->f0C = a;
    self->f10 = b;
}
