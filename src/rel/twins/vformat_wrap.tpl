//@ reference: fn_1_13A2DC
// variadic front end: builds the va_list and forwards it to ${s1}
#include "rel/twins.h"
#include "sdk/msl/stdarg.h"
extern "C" int ${s1}(char* dst, s32 size, const char* fmt, va_list ap);
extern "C" int ${name}(char* dst, s32 size, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    return ${s1}(dst, size, fmt, ap);
}
