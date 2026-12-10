// Engine unit .text 0x8006A66C..0x8006A798: inserts (or replaces) a counted
// slice into the string buffer at a position, growing it, then releases the old
// block. Flags: cflags_engine (GC/2.7).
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
void fn_8006A538(StringBuf* self, const char* src, igU32 len);

void fn_8006A66C(StringBuf* self, const char* src, igU32 pos, igU32 len) {
    if (len == 0)
        return;
    if (src == 0)
        return;
    if (self->_C == 0) {
        fn_8006A538(self, src, len);
        return;
    }
    igU32 newLen = len + self->_C;
    char* buf = (char*)fn_8005A648(self, newLen + 1);
    if (pos >= self->_C) {
        memcpy(buf, self->_8, self->_C);
        memcpy(buf + self->_C, src, len);
        buf[newLen] = 0;
    } else if (pos == 0) {
        memcpy(buf, src, len);
        memcpy(buf + len, self->_8, self->_C + 1);
    } else {
        memcpy(buf, self->_8, pos);
        memcpy(buf + pos, src, len);
        memcpy(buf + pos + len, self->_8 + pos, self->_C - pos + 1);
    }
    if (self->_8)
        fn_8005A814(self, self->_8);
    self->_8 = buf;
    self->_C = newLen;
}
}
