// Engine unit .text 0x80066804..0x8006684C: parse one number from a string
// (retail fn_80066804, 1 function). The first vararg is forwarded, the parsed
// value is returned. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" char lbl_801FBF10[];

extern "C" int fn_80066804(void* a1, void* a2, const char* str) {
    int v = 0;
    sscanf(str, lbl_801FBF10, a2, &v);
    return v;
}
