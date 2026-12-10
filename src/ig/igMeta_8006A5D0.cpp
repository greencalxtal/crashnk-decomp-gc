// Engine unit .text 0x8006A5D0..0x8006A628: assigns a C string to the string
// buffer (or clears it for a null pointer). Flags: cflags_engine (GC/2.7).
#include "ig/ig_types.h"

struct StringBuf {
    void* _0;
    void* _4;
    char* _8;
    igU32 _C;
};

extern "C" {
void fn_8006A538(StringBuf* self, const char* src, igU32 len);
void fn_8006A628(StringBuf* self);
igU32 strlen(const char* s);

void fn_8006A5D0(StringBuf* self, const char* src) {
    if (src)
        fn_8006A538(self, src, strlen(src));
    else
        fn_8006A628(self);
}
}
