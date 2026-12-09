// Engine unit .text 0x8001B5A0..0x8001B618: two teardown steps
// (2 functions). Retail names unknown; they keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"

extern "C" void fn_80058A30(void* self);
extern "C" void fn_80058A54(void* self);
extern "C" igU32 lbl_801EEC38;

extern "C" void fn_8001B5A0(igArenaMemoryPool* self) {
    self->vf_140();
    fn_80058A30(self);
}

extern "C" void fn_8001B5E0(igArenaMemoryPool* self) {
    fn_80058A54(self);
    self->_70 = lbl_801EEC38;
}
