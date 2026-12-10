//@ reference: fn_1_1A17D8
// compares 0x10 bytes and returns whether they are equal
#include "rel/twins.h"
extern "C" int ${s1}(const void* a, const void* b, u32 n);
extern "C" bool ${name}(void* unused, void* a, void* b) {
    return ${s1}(a, b, 0x10) == 0;
}
