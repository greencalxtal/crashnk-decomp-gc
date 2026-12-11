// REL unit .text 0x23939C..0x239428 (inside auto/tu_2390fc): vsprintf wrapper
// with the varargs list built on the stack.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "sdk/msl/stdarg.h"

extern "C" int vsprintf(char* buffer, const char* format, va_list args);

extern "C" int fn_1_23939C(char* buffer, const char* format, ...) {
    va_list args;
    va_start(args, format);
    return vsprintf(buffer, format, args);
}
