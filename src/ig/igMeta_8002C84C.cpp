// Engine unit .text 0x8002C84C..0x8002C894: parse one number from a string
// (retail fn_8002C84C, 1 function). The first vararg is forwarded, the parsed
// value is returned. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" char lbl_801F3638[];

extern "C" int fn_8002C84C(void* a1, void* a2, const char* str) {
    int v = 0;
    sscanf(str, lbl_801F3638, a2, &v);
    return v;
}
