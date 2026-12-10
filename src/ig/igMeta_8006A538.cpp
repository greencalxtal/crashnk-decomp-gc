// Engine unit .text 0x8006A538..0x8006A5D0: assigns a counted character slice
// to the string buffer of an object (buffer at +8, length at +0xC), releasing
// the old block. Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_types.h"

struct StringBuf {
    void* _0;
    void* _4;
    char* _8;
    igU32 _C;
};

extern "C" {
void* fn_8005A648(void* self, igU32 size);
void fn_8005A814(void* self, void* block);
void* memcpy(void* dst, const void* src, igU32 size);

void fn_8006A538(StringBuf* self, const char* src, igU32 len) {
    char* old = self->_8;
    if (src == 0 || len == 0) {
        self->_8 = 0;
        self->_C = 0;
    } else {
        self->_8 = (char*)fn_8005A648(self, len + 1);
        memcpy(self->_8, src, len);
        self->_8[len] = 0;
        self->_C = len;
    }
    if (old)
        fn_8005A814(self, old);
}
}
