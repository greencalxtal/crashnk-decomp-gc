// Engine unit .text 0x80055690..0x800556B4: string length of the third argument.
#include "ig/ig_types.h"

extern "C" igU32 strlen(const char*);

extern "C" igU32 fn_80055690(void* self, void* unused, const char* s) {
    return strlen(s);
}
