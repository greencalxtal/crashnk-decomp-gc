// cri unit .text 0x801DF160-0x801DF240: init stub (fn_801DF160) and the
// printf-style reporter fn_801DF184, which formats into the 0x100-byte
// buffer at lbl_80294758 and hands it to fn_801ABF10.
#include "sdk/msl/stdarg.h"

extern "C" {
void* memset(void*, int, unsigned long);
int vsprintf(char*, const char*, va_list);
void fn_801AB950(int idx);
void fn_801ABF10(const char* s);
}

extern char lbl_80294758[];

extern "C" void fn_801DF160(void) {
    fn_801AB950(6);
}

extern "C" void fn_801DF184(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    memset(lbl_80294758, 0, 0x100);
    vsprintf(lbl_80294758, fmt, ap);
    va_end(ap);
    fn_801ABF10(lbl_80294758);
}
