// Engine unit .text 0x8005E220..0x8005E2AC: varargs forwarder.
#include "sdk/msl/stdarg.h"

extern "C" void fn_8005E2AC(const char*, va_list);

extern "C" void fn_8005E220(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fn_8005E2AC(fmt, ap);
    va_end(ap);
}
