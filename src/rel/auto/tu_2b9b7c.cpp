// main_rel unit .text 0x2B9B7C-0x2BA3A4
// Vertex welding (fn_1_2B9B7C) and bit vector resize / erase.
typedef unsigned char u8;
typedef unsigned int u32;

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Vec4Vec {
    u32 cap;      // 0x0
    u32 size;     // 0x4
    Vec4 *begin;  // 0x8
};

struct BitVec {
    u32 cap;    // 0x0, in bits
    u32 size;   // 0x4, in bits
    u32 *data;  // 0x8
};

struct BitIter {
    BitIter() {}
    BitIter(BitVec *v, u32 o) : vec(v), off(o) {}
    BitVec *vec;
    u32 off;
};

extern "C" {
void fn_1_1DA4C4(Vec4Vec *v, Vec4 *pos, u32 n, const Vec4 *value);
void *fn_1_1DAA48(void *self, short flags);
void fn_1_1DAAA8(Vec4Vec *v);
void fn_1_2B9334(BitVec *v, BitIter *pos, u32 n, const u8 *value);
BitIter fn_1_2B9DD0(BitVec *v, BitIter first, BitIter last);
void fn_1_2B9E84(BitVec *v, BitIter pos, u32 n);

// Drops points closer than eps to an earlier one; keeps the input unless
// more than 3 remain.
u8 fn_1_2B9B7C(Vec4Vec *v, float eps) {
    Vec4Vec tmp;
    tmp.cap = 0;
    tmp.size = 0;
    tmp.begin = 0;
    float eps2 = eps * eps;
    u32 i;

    for (i = 0; i < v->size; i++) {
        u8 found = 0;
        for (u32 j = 0; j < tmp.size; j++) {
            Vec4 d;
            d.x = v->begin[i].x - tmp.begin[j].x;
            d.y = v->begin[i].y - tmp.begin[j].y;
            d.z = v->begin[i].z - tmp.begin[j].z;
            if (d.x * d.x + d.y * d.y + d.z * d.z < eps2) {
                found = 1;
                break;
            }
        }
        if (!found) {
            fn_1_1DA4C4(&tmp, tmp.begin + tmp.size, 1, &v->begin[i]);
        }
    }
    if (tmp.size > 3) {
        fn_1_1DAAA8(v);
        for (i = 0; i < tmp.size; i++) {
            fn_1_1DA4C4(v, v->begin + v->size, 1, &tmp.begin[i]);
        }
        fn_1_1DAA48(&tmp, 0);
        return 1;
    }
    fn_1_1DAA48(&tmp, 0);
    return 0;
}

// resize(n, value)
void fn_1_2B9D28(BitVec *v, u32 n, u8 value) {
    u32 size = v->size;
    if (n > size) {
        BitIter end(v, size);
        fn_1_2B9334(v, &end, n - size, &value);
    } else if (n < size) {
        fn_1_2B9DD0(v, BitIter(v, n), BitIter(v, size));
    }
}

// erase(first, last)
BitIter fn_1_2B9DD0(BitVec *v, BitIter first, BitIter last) {
    if (first.off == last.off) {
        return first;
    }
    u32 n = last.off - first.off;
    if (v->size - last.off != 0) {
        fn_1_2B9E84(v, last, n);
    }
    v->size -= n;
    return first;
}

// Shift the bits from pos.off to the end down by n.
// Shifts by 32 (n % 32 == 0) give 0 with PowerPC slw.
// Retail quirk, kept: the start-bit mask is also applied to the last word, so
// its bits below (start % 32) stay unshifted.
void fn_1_2B9E84(BitVec *v, BitIter pos, u32 n) {
    u32 words = n >> 5;
    u32 start = pos.off - n;
    u32 count = ((v->size - 1) >> 5) + 1;
    u32 mask = 0xFFFFFFFF << (start & 31);
    u32 first = start >> 5;
    u32 end = count - words;
    u32 i;

    if (words != 0) {
        if (mask == 0xFFFFFFFF) {
            v->data[first] = v->data[first + words];
        } else {
            u32 keep = v->data[first] & ~mask;
            v->data[first] = v->data[first + words];
            v->data[first] &= mask;
            v->data[first] |= keep;
        }
        for (i = first + 1; i < end; i++) {
            v->data[i] = v->data[i + words];
        }
    }
    u32 sh = n & 31;
    if (mask == 0xFFFFFFFF) {
        v->data[first] >>= sh;
        if (first < count - 1) {
            v->data[first] |= v->data[first + 1] << (32 - sh);
        }
    } else {
        u32 w = v->data[first];
        v->data[first] = w >> sh;
        if (first < count - 1) {
            v->data[first] |= v->data[first + 1] << (32 - sh);
        }
        u32 keep = w & ~mask;
        v->data[first] &= mask;
        v->data[first] |= keep;
    }
    for (i = first + 1; i < count - 1; i++) {
        v->data[i] >>= sh;
        v->data[i] |= v->data[i + 1] << (32 - sh);
    }
    if (first != count - 1) {
        if (mask == 0xFFFFFFFF) {
            v->data[count - 1] >>= sh;
        } else {
            u32 w = v->data[count - 1];
            u32 keep = w & ~mask;
            v->data[count - 1] = w >> sh;
            v->data[count - 1] &= mask;
            v->data[count - 1] |= keep;
        }
    }
}
}
