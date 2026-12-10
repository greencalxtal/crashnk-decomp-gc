//@ reference: fn_1_8394C
// forwards one argument to a 9-argument call on a global object and a global
// string, with the other arguments zero (2 more copies).
#include "rel/twins.h"

extern "C" void* ${s1};
extern "C" char ${s2}[];
extern "C" void ${s3}(void*, char*, int, int, int, int, int, int, int);

extern "C" void ${name}(int unused, int b) {
    ${s3}(${s1}, ${s2}, b, 0, 0, 0, 0, 0, 0);
}
