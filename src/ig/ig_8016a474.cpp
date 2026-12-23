// Engine unit .text 0x8016A474..0x8016A4A8 (fn_8016A474): forwards its two
// arguments and self->8 to fn_80029470; the out-parameter is not read back.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" void fn_80029470(void* out, void* obj, igU32 a, igU32 b);

extern "C" void fn_8016A474(void* self, igU32 a1, igU32 a2) {
    igU32 tmp[2];
    fn_80029470(tmp, *(void**)((char*)self + 0x8), a1, a2);
}
