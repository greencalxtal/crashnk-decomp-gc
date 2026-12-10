// Engine unit .text 0x8005A858..0x8005A8B4: copies a C string into the
// engine string buffer of an object (fn_8005A858).
#include "ig/ig_types.h"

extern "C" void* fn_8005A648(void* self, igS32 size);
extern "C" char* strcpy(char* dst, const char* src);
extern "C" unsigned strlen(const char* s);

extern "C" char* fn_8005A858(void* self, const char* src) {
    char* dst = (char*)fn_8005A648(self, (igS32)strlen(src) + 1);
    strcpy(dst, src);
    return dst;
}
