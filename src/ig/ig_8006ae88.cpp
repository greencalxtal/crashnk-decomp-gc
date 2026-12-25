// ig unit .text 0x8006AE88-0x8006AF4C: trims the string read for self+8 of
// leading and trailing whitespace and passes it to fn_8006A5D0.
#include "ig/ig_types.h"

extern "C" {
extern unsigned char __ctype_map[256];
unsigned long strlen(const char* s);
char* fn_8005A858(void* self, void* p);
void fn_8006A5D0(void* handle, const char* name);
void fn_8004B2E0(void* p);
}

static inline int isSpace(char c) {
    return __ctype_map[(igU8)c] & 6;
}

extern "C" void fn_8006AE88(void* self) {
    if (*(void**)((char*)self + 8) != 0) {
        char* str = fn_8005A858(self, *(void**)((char*)self + 8));
        int i = strlen(str) - 1;
        while (i >= 0 && isSpace(str[i])) {
            str[i] = 0;
            i--;
        }
        char* p = str;
        for (char c; (c = *p) != 0 && isSpace(c); p++) {}
        fn_8006A5D0(self, p);
        fn_8004B2E0(str);
    }
}
