// Engine unit .text 0x8002A5B8..0x8002A5F0: construct then clear the name (fn_8002A5B8).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" void fn_80058A58(void* self);
extern "C" void fn_80057B94(void* obj, igS32 value);

extern "C" void fn_8002A5B8(void* self) {
    fn_80058A58(self);
    fn_80057B94(self, 0);
}
