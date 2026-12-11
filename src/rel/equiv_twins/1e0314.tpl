//@ group: fn_1_1E0314
//@ reference: fn_1_1E0314
// 148 B, 2 copies. Two class checks: keep an argument only when its class
// probe against the given meta object returns a non-zero byte, then hand both
// results to the pair function and return null.
#include "rel/twins.h"

extern "C" {
extern void* ${s1};   // first meta object
extern void* ${s3};   // second meta object
extern int ${s2}(void* obj, void* meta);
extern void ${s4}(void* a, void* b);
}

extern "C" int ${name}(void* a, void* b) {
    void* x = 0;
    if (a != 0 && (${s2}(a, ${s1}) & 0xFF) != 0) {
        x = a;
    }
    void* y = 0;
    if (b != 0 && (${s2}(b, ${s3}) & 0xFF) != 0) {
        y = b;
    }
    ${s4}(y, x);
    return 0;
}
