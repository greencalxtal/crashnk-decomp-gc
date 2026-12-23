// Engine unit .text 0x80069C44..0x80069CA4: releases the reference that a
// holder slot keeps on a refcounted string (fn_80069C44).
// Equivalent, not matching: retail never sets r4 before calling fn_800694A4,
// so the caller's r4 is passed through as found (this takes it as `off`).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct Holder {
    igU8 _00[0x35];
    igU8 active35; // 0x35: non-zero while the slot holds a string
};

extern "C" void fn_800694A4(Holder* self, igU32 off, void** src);

extern "C" void fn_80069C44(Holder* self, igU32 off) {
    if (self->active35 != 0) {
        void* p = 0;
        fn_800694A4(self, off, &p);
        if (p) {
            igS32 n = *(igS32*)((igU8*)p - 4) - 1;
            *(igS32*)((igU8*)p - 4) = n;
            if (n == 0) {
                void** block = (void**)((igU8*)p - 8);
                fn_8006BD54(*block, block);
            }
        }
    }
}
