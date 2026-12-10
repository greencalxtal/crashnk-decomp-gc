// Engine unit .text 0x8006F790..0x8006F920: a 2-bit tag table indexed by
// memory-page number (5 functions). fn_8006F790 reads one 2-bit field,
// fn_8006F7A8 writes it, fn_8006F7D0 fills a run, fn_8006F830 compares a run
// against a value and returns how many entries matched, fn_8006F8C0 counts the
// tags into a 4-entry histogram. Reconstructed from the retail disassembly;
// the index arithmetic (word index index>>2, shift (index&0xF)*2) follows the
// asm exactly.
#include "ig/ig_types.h"

extern "C" igU32 fn_8006F790(igU32* table, igU32 index) {
    return (table[index >> 2] >> ((index & 0xF) << 1)) & 3;
}

extern "C" void fn_8006F7A8(igU32* table, igU32 index, igU32 value) {
    igU32 shift = (index & 0xF) << 1;
    igU32* word = &table[index >> 2];
    *word = (*word & ~(3u << shift)) | (value << shift);
}

extern "C" void fn_8006F7D0(igU32* table, igU32 index, igU32 count, igU32 value) {
    while (count != 0) {
        count--;
        fn_8006F7A8(table, index, value);
        index++;
    }
}

extern "C" igU32 fn_8006F830(igU32* table, igU32 index, igU32 count, igU32 expected,
                            igU32 mask) {
    igU32 matched = 0;
    while (index < 0x4000) {
        if (count == 0)
            return matched;
        count--;
        if ((fn_8006F790(table, index) & mask) != expected)
            return matched;
        matched++;
        index++;
    }
    return matched;
}

extern "C" void fn_8006F8C0(igU32* table, igU32* counts) {
    for (igU32 i = 0; i < 0x4000; i++)
        counts[fn_8006F790(table, i)] += 1;
}
