// ig unit .text 0x800E5574-0x800E5584

#include "ig/ig_types.h"

typedef igU8 u8;

struct WordArray {
    u8 _00[8];
    igU32* data;    // +0x08
};

// The second argument (r4) is unused by retail.
extern "C" igU32* fn_800E5574(WordArray* self, igS32 unused, igS32 idx) {
    return self->data + idx;
}
