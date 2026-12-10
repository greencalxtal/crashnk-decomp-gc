// REL unit .text 0x13A2DC..0x13A3B0 (carved from auto/tu_138cf0).
//
// fn_1_13A2DC is the variadic front end of the REL formatter fn_1_138F60: it
// builds the va_list from its varargs and forwards (dst, size, fmt, ap).
// fn_1_13A368 formats one string into dst with the "%s" object at
// lbl_1_data_18F84 and returns dst.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "sdk/msl/stdarg.h"

extern "C" {
extern char lbl_1_data_18F84[];

void fn_1_138F60(char* dst, int size, const char* fmt, va_list ap);

void fn_1_13A2DC(char* dst, int size, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fn_1_138F60(dst, size, fmt, ap);
}

char* fn_1_13A368(char* dst, const char* src, int size) {
    fn_1_13A2DC(dst, size, lbl_1_data_18F84, src);
    return dst;
}
} // extern "C"
