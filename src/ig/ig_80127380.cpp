// Engine unit .text 0x80127380..0x801274F4 (1 function): fn_80127380, the
// bit-array setter of the container at self+0x2C. It grows the array to hold
// bit `index` (new bits are set to 1 when they appear), then sets or clears
// bit `index` by `flag`. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" void fn_800282F4(void* array, igS32 count, igS32 elementSize);

/* Writes bit `bit` of the array (words at c+0x10, count words at c+0x8).
 * Retail reads the word first and skips only the write when the array is empty
 * or the word lies past it. */
static inline void putBit(char* c, igS32 bit, igU8 value) {
    igS32 count = *(igS32*)(c + 0x8);
    igS32 word = (igS32)((igU32)bit >> 5);
    igU32* words = *(igU32**)(c + 0x10);
    igU32 mask = 1u << (bit & 31);
    igU32 v = words[word];
    v = value ? (v | mask) : (v & ~mask);
    if (count != 0 && word < count)
        words[word] = v;
}

extern "C" void fn_80127380(char* self, igS32 index, igU8 flag) {
    char* c = *(char**)(self + 0x2C);
    igS32 old = *(igS32*)(c + 0x14);
    if (old <= index) {
        igS32 next = index + 1;
        *(igS32*)(c + 0x14) = next;
        igS32 words = (igS32)(((igU32)next + 31) >> 5);
        if (words > *(igS32*)(c + 0xC))
            fn_800282F4(c, words, 4);
        else
            *(igS32*)(c + 0x8) = words;
        for (igS32 b = old; b <= index; b++)
            putBit(*(char**)(self + 0x2C), b, 1);
    }
    putBit(*(char**)(self + 0x2C), index, flag);
}
