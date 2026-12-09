//@ reference: fn_8002C84C
// sscanf wrapper: scan into a local and return it.
#include "main/twins.h"
extern "C" int ${s2}(const char*, const char*, ...);
extern "C" char ${s1}[];
extern "C" int ${name}(int a, int b, const char* str) {
    int v = 0;
    ${s2}(str, ${s1}, b, &v);
    return v;
}
