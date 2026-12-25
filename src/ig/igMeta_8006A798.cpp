// Engine unit .text 0x8006A798..0x8006A7E4: lowercases every byte of the
// string buffer in place (equivalent, docs/EQUIVALENT.md). Same loop, compare
// and ctype test as retail; mwcc GC/2.7 emits the index mask as an `extsb`
// where retail has one `clrlwi` (4 bytes, 17/19 words).
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_types.h"

struct StringBuf {
    void* _0;
    void* _4;
    char* _8;
    igU32 _C;
};

extern "C" {
extern unsigned char __ctype_map[256];

static inline int isUp(int c) { return __ctype_map[(unsigned char)c] & 0x80; }
void fn_8006A798(StringBuf* self) {
    char* p = self->_8;
    char* end = p + self->_C;
    for (; p < end; p++) {
        int c = (unsigned char)*p;
        if (isUp(c))
            *p = c + 0x20;
    }
}
}
