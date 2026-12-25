// ig unit .text 0x800F9F40-0x800FA304
// A bit set: +0x08 word count, +0x0C word capacity, +0x10 word data, +0x14 bit count.
// fn_800F9F40 / fn_800FA014 fill the word data with -1 / 0 (switch of unrolled stores,
// memset past 16 words). fn_800FA0E8 resizes the set, fn_800FA234 sets or clears one bit.

#include "ig/ig_twins.h"

// retail calls fn_800FA0E8 from fn_800FA234
#pragma auto_inline off

struct igBitSet {
    igU8 _00[8];
    igU32 words;
    igU32 cap;
    igU32* data;
    igU32 bits;
};

extern "C" {
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void* memset(void*, int, unsigned long);
extern igU32 lbl_802160E8;
}

extern "C" void fn_800F9F40(igBitSet* self) {
    igU32* d = self->data;
    switch (self->words) {
    case 16:
        d[15] = 0xFFFFFFFF;
        /* fallthrough */
    case 15:
        d[14] = 0xFFFFFFFF;
        /* fallthrough */
    case 14:
        d[13] = 0xFFFFFFFF;
        /* fallthrough */
    case 13:
        d[12] = 0xFFFFFFFF;
        /* fallthrough */
    case 12:
        d[11] = 0xFFFFFFFF;
        /* fallthrough */
    case 11:
        d[10] = 0xFFFFFFFF;
        /* fallthrough */
    case 10:
        d[9] = 0xFFFFFFFF;
        /* fallthrough */
    case 9:
        d[8] = 0xFFFFFFFF;
        /* fallthrough */
    case 8:
        d[7] = 0xFFFFFFFF;
        /* fallthrough */
    case 7:
        d[6] = 0xFFFFFFFF;
        /* fallthrough */
    case 6:
        d[5] = 0xFFFFFFFF;
        /* fallthrough */
    case 5:
        d[4] = 0xFFFFFFFF;
        /* fallthrough */
    case 4:
        d[3] = 0xFFFFFFFF;
        /* fallthrough */
    case 3:
        d[2] = 0xFFFFFFFF;
        /* fallthrough */
    case 2:
        d[1] = 0xFFFFFFFF;
        /* fallthrough */
    case 1:
        d[0] = 0xFFFFFFFF;
        break;
    case 0:
        break;
    default:
        memset(d, 0xFF, self->words * 4);
        break;
    }
}

extern "C" void fn_800FA014(igBitSet* self) {
    igU32* d = self->data;
    switch (self->words) {
    case 16:
        d[15] = 0;
        /* fallthrough */
    case 15:
        d[14] = 0;
        /* fallthrough */
    case 14:
        d[13] = 0;
        /* fallthrough */
    case 13:
        d[12] = 0;
        /* fallthrough */
    case 12:
        d[11] = 0;
        /* fallthrough */
    case 11:
        d[10] = 0;
        /* fallthrough */
    case 10:
        d[9] = 0;
        /* fallthrough */
    case 9:
        d[8] = 0;
        /* fallthrough */
    case 8:
        d[7] = 0;
        /* fallthrough */
    case 7:
        d[6] = 0;
        /* fallthrough */
    case 6:
        d[5] = 0;
        /* fallthrough */
    case 5:
        d[4] = 0;
        /* fallthrough */
    case 4:
        d[3] = 0;
        /* fallthrough */
    case 3:
        d[2] = 0;
        /* fallthrough */
    case 2:
        d[1] = 0;
        /* fallthrough */
    case 1:
        d[0] = 0;
        break;
    case 0:
        break;
    default:
        memset(d, 0, self->words * 4);
        break;
    }
}

// Resize to `n` bits: the word count follows, new words take lbl_802160E8, the
// spare bits of the old last word are cleared when the set grows.
extern "C" void fn_800FA0E8(igBitSet* self, igU32 n) {
    igU32 oldBits = self->bits;
    if (n <= oldBits) {
        self->bits = n;
        igU32 words = (n + 31) >> 5;
        if ((igS32)words > (igS32)self->cap)
            fn_800282F4(self, words, 4);
        else
            self->words = words;
        return;
    }
    igU32 oldWords = self->words;
    igU32 words = (n + 31) >> 5;
    igU32 rb = oldBits & 31;
    self->bits = n;
    if ((igS32)words > (igS32)self->cap)
        fn_800282F4(self, words, 4);
    else
        self->words = words;
    if (rb != 0) {
        // Retail reads the old last word before the range test.
        igU32 v = self->data[oldWords - 1] & ((1u << rb) - 1);
        if (self->words != 0 && (igS32)(oldWords - 1) >= 0 && (igS32)(oldWords - 1) < (igS32)self->words)
            self->data[oldWords - 1] = v;
    }
    for (igS32 i = oldWords; i < (igS32)self->words; i++)
        self->data[i] = lbl_802160E8;
}

// Set (value != 0) or clear the bit at index self->bits - 1 after the resize to self->bits + 1.
extern "C" void fn_800FA234(igBitSet* self, igU32 value) {
    igU32 idx = self->bits;
    fn_800FA0E8(self, idx + 1);
    igU32 bit = 1u << (idx & 31);
    igS32 wi = (igS32)(idx >> 5);
    if (value & 0xFF) {
        if (self->words != 0 && wi >= 0 && wi < (igS32)self->words)
            self->data[wi] |= bit;
    } else {
        if (self->words != 0 && wi >= 0 && wi < (igS32)self->words)
            self->data[wi] &= ~bit;
    }
}
