// ig unit .text 0x800E54E0-0x800E5564
// Growable word array (memory-pool backed).

#include "ig/ig_types.h"

typedef igU8 u8;

extern "C" void* fn_8005A728(void* self, void* old, igU32 bytes);
extern "C" void fn_8005A814(void* self, void* block);

struct WordArray {
    u8 _00[8];
    igU32* data;    // +0x08
    igS32 count;    // +0x0C
    igS32 extra;    // +0x10
};

extern "C" igU32 fn_800E54E0(WordArray* self, igS32 count, igS32 extra) {
    self->extra = extra;
    self->count = count;
    igU32 bytes = self->count << 2;
    if (bytes != 0) {
        self->data = (igU32*)fn_8005A728(self, self->data, bytes);
    } else {
        if (self->data != 0) {
            fn_8005A814(self, self->data);
        }
        self->data = 0;
    }
    return bytes;
}

extern "C" void fn_800E5554(WordArray* self, igS32 idx, igU32 value) {
    self->data[idx] = value;
}
