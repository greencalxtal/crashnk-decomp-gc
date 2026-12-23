// Engine unit .text 0x8006A950..0x8006A980: forwards (self, arg, fmt) to the
// variadic print helper fn_8006A9FC as (self, fmt, arg). Flags: cflags_engine.

#include "ig/ig_object.h"

extern "C" igU32 fn_8006A9FC(void* self, const char* fmt, ...);

extern "C" igU32 fn_8006A950(void* self, igS32 arg, const char* fmt) {
    return fn_8006A9FC(self, fmt, arg);
}
