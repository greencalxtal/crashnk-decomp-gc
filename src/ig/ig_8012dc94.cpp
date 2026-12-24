// ig unit (fn_8012DC94): clears bit `n` of the bit array held by the list at +0x20.
#include "global.h"

struct WordList {
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    u32* data;
};

struct BitSet {
    u8 _00[0x20];
    WordList* words;
};

extern "C" void fn_8012DC94(BitSet* self, u32 n) {
    WordList* l = self->words;
    u32 w = n >> 5;
    u32 value = l->data[w] & ~(1 << (n & 31));
    if (l->count != 0 && (s32)w >= 0 && (s32)w < l->count)
        l->data[w] = value;
}
