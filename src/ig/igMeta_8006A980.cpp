// Engine unit .text 0x8006A980..0x8006A9A4: forwards (self, fmt, float) to the
// variadic print helper fn_8006A9FC, which takes (void* self, const char* fmt, ...).
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

extern "C" igU32 fn_8006A9FC(void* self, const char* fmt, ...);

extern "C" void fn_8006A980(void* self, const char* fmt, float value) {
    fn_8006A9FC(self, fmt, value);
}
