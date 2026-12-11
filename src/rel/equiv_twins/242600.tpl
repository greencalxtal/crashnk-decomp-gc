//@ group: fn_1_242600
//@ reference: fn_1_242600
// 136 B, 3 copies. Build two 0xC-byte string handles from rodata strings
// through the same constructor, append both to the object (the second append
// receives the first call's return value in r3, so the append returns the
// object pointer), destroy them in reverse order with -1 and finish with the
// object's reset call. The first argument is overwritten before any use (the
// object arrives in r4).
#include "rel/twins.h"

extern "C" {
extern char ${s1}[];   // first rodata string
extern char ${s3}[];   // second rodata string
extern void ${s2}(void* out, const char* str, int n);
extern void* ${s4}(void* self, void* str);
extern void ${s5}(void* str, int n);
extern void ${s6}(void* self, int n);
}

extern "C" void ${name}(void* unused, void* self) {
    u32 a[3];
    u32 b[3];
    ${s2}(a, ${s1}, 0);
    ${s2}(b, ${s3}, 0);
    void* p = ${s4}(self, a);
    ${s4}(p, b);
    ${s5}(b, -1);
    ${s5}(a, -1);
    ${s6}(self, 0);
}
