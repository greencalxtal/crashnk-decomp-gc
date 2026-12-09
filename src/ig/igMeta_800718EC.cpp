// Engine unit .text 0x800718EC..0x80071934: parse one number from a string
// (retail fn_800718EC, 1 function). The first vararg is forwarded, the parsed
// value is returned. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" char lbl_801FD7D8[];

extern "C" int fn_800718EC(void* a1, void* a2, const char* str) {
    int v = 0;
    sscanf(str, lbl_801FD7D8, a2, &v);
    return v;
}
