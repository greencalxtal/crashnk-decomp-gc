// main_rel unit .text 0x2B9840-0x2B9B4C
// Bit vector: open a gap of n bits at pos by shifting the tail up.
typedef unsigned int u32;

struct BitVec {
    u32 cap;    // 0x0, in bits
    u32 size;   // 0x4, in bits
    u32 *data;  // 0x8
};

struct BitIter {
    BitVec *vec;
    u32 off;
};

extern "C" void fn_1_2B9840(BitVec *v, BitIter pos, u32 n) {
    u32 words = n >> 5;
    u32 first = (pos.off >> 5) + words;
    u32 mask = 0xFFFFFFFF << (pos.off & 31);
    u32 last = (v->size + n - 1) >> 5;
    u32 i;

    if (words != 0) {
        for (i = last; i >= first; i--) {
            v->data[i] = v->data[i - words];
        }
    }
    u32 sh = n & 31;
    for (i = last; i > first; i--) {
        v->data[i] <<= sh;
        // sh == 0 shifts by 32, which gives 0 with PowerPC srw
        v->data[i] |= v->data[i - 1] >> (32 - sh);
    }
    if (words != 0 || mask == 0xFFFFFFFF) {
        v->data[first] <<= sh;
    } else {
        u32 w = v->data[first];
        u32 keep = w & ~mask;
        v->data[first] = w << sh;
        v->data[first] &= mask;
        v->data[first] |= keep;
    }
}
