// Engine unit .text 0x8005E37C..0x8005E408: varargs forwarder.
#include "sdk/msl/stdarg.h"

extern "C" void fn_8005E408(const char*, va_list);

extern "C" void fn_8005E37C(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fn_8005E408(fmt, ap);
    va_end(ap);
}
