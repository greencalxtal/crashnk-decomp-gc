// REL unit .text 0x2B94DC..0x2B9840 (carved from auto/tu_2b94dc): bit-array
// helpers.  fn_1_2B94DC sets or clears the bit range [start, start+count) of a
// bitset {+8 data}; fn_1_2B976C copies a bit range between two bit arrays with
// independent bit offsets.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct BitSet {
    u8 pad0[8];
    u32 *data;   // 0x08
};

extern "C" {
void fn_1_2B94DC(BitSet *b, u32 start, u32 count, u8 value);
void fn_1_2B976C(BitSet *b, u32 *src, u32 start, u32 end, u32 dst);
}

void fn_1_2B94DC(BitSet *b, u32 start, u32 count, u8 value) {
    u32 end = start + count;
    u32 sw = start >> 5;
    u32 ew = (end - 1) >> 5;
    u32 m1 = 0xFFFFFFFF << (start & 31);
    u32 m2 = 0xFFFFFFFF >> (32 - (end & 31));
    u32 i;

    if (sw == ew) {
        u32 m = m1 & m2;
        if (value != 0) {
            b->data[sw] |= m;
        } else {
            b->data[sw] &= ~m;
        }
        return;
    }
    if (value != 0) {
        b->data[sw] |= m1;
        for (i = sw + 1; i < ew; i++) {
            b->data[i] = 0xFFFFFFFF;
        }
        b->data[ew] |= m2;
    } else {
        b->data[sw] &= ~m1;
        for (i = sw + 1; i < ew; i++) {
            b->data[i] = 0;
        }
        b->data[ew] &= ~m2;
    }
}

void fn_1_2B976C(BitSet *b, u32 *src, u32 start, u32 end, u32 dst) {
    while (start != end) {
        u32 sb = start & 31;
        u32 n = end - start;
        u32 rem = 32 - sb;
        u32 db = dst & 31;
        u32 val;
        u32 mA;
        u32 mB;
        u32 mask;
        u32 keep;
        u32 di;

        if (n > rem) {
            n = rem;
        }
        rem = 32 - db;
        if (n > rem) {
            n = rem;
        }
        rem = 32 - ((start + n) & 31);
        mA = 0xFFFFFFFF;
        mB = 0xFFFFFFFF;
        mA <<= sb;
        if (rem < 32) {
            mB >>= rem;
        }
        val = src[start >> 5];
        mask = mA & mB;
        keep = mask & val;
        if (sb < db) {
            u32 sh = db - sb;
            keep <<= sh;
            mask <<= sh;
        } else if (db < sb) {
            u32 sh = sb - db;
            keep >>= sh;
            mask >>= sh;
        }
        di = dst >> 5;
        start += n;
        dst += n;
        b->data[di] &= ~mask;
        b->data[di] |= keep;
    }
}
