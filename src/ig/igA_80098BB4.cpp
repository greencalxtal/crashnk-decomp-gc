// Engine unit .text 0x80098BB4..0x80098C54: teardown of one object. Mode 1
// releases six references at 0x48..0x5C and clears them; mode 2 forwards to
// fn_80097578 with the object and two zeroes (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_80097578(void*, int, int);
}

struct Self {
    igU8 _00[0x48];
    igObject* refs[6]; // 0x48..0x5C
};

extern "C" void fn_80098BB4(Self* self, int mode) {
    switch (mode) {
    case 1:
        for (int i = 0; i < 6; i++) {
            igObject* o = self->refs[i];
            if (o != 0) {
                o->release();
                self->refs[i] = 0;
            }
        }
        break;
    case 2:
        fn_80097578(self, 0, 0);
        break;
    }
}
