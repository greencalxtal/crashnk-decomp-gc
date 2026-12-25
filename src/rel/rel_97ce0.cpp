// REL unit .text 0x97CE0..0x97D54 (inside auto/tu_097ce0): erases the 8-byte
// element at pos from the vector {count +4, begin +8} by shifting the tail
// left, decrements the count and returns pos.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;

struct Pair {
    u32 a;
    u32 b;
};

extern "C" Pair* fn_1_97CE0(u32* self, Pair* pos) {
    Pair* begin = (Pair*)self[2];
    u32 count = self[1];
    Pair* end = begin + count;
    if (end - pos != 1) {
        Pair* src = pos + 1;
        Pair* dst = pos;
        u32 n = ((u32)end - (u32)src + 7) >> 3;
        if (src < end) {
            do {
                dst->a = src->a;
                dst->b = src->b;
                src++;
                dst++;
            } while (--n);
        }
    }
    // re-read: the shifted range may overlap self
    self[1] = self[1] - 1;
    return pos;
}
