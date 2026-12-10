// Engine unit .text 0x8006A628..0x8006A66C: releases the string buffer block
// and clears buffer and length. Flags: cflags_engine (GC/2.7).
#include "ig/ig_types.h"

struct StringBuf {
    void* _0;
    void* _4;
    char* _8;
    igU32 _C;
};

extern "C" {
void fn_8005A814(void* self, void* block);

void fn_8006A628(StringBuf* self) {
    if (self->_8)
        fn_8005A814(self, self->_8);
    self->_8 = 0;
    self->_C = 0;
}
}
