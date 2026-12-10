//@ reference: fn_1_138AA8
// reports the second argument through ${s1} and returns 0
#include "rel/twins.h"
extern "C" void ${s1}(const char* fmt, ...);
extern "C" s32 ${name}(void* unused, const char* fmt) {
    ${s1}(fmt);
    return 0;
}
