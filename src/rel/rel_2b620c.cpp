// REL unit .text 0x2B620C..0x2B67B0: float-keyed sort of 16-byte entries
// (Hoare partition, recursion on the left part, loop on the right part) and
// the helpers it uses. Names are local placeholders for the Havok code.
// Equivalent, not matched: the retail sort is unrolled into three partition
// levels; the three levels are the same algorithm, written once here.

typedef unsigned int u32;
typedef signed int s32;

struct SortEntry {
    u32 w0;             // 0x00
    u32 w1;             // 0x04
    float key;          // 0x08, sort key
    u32 w3;             // 0x0C
};

// fn_1_2B654C: a->key < b->key
extern "C" s32 fn_1_2B654C(const SortEntry* a, const SortEntry* b) {
    return a->key < b->key;
}

// fn_1_2B6564: 16-byte copy
extern "C" void fn_1_2B6564(SortEntry* dst, const SortEntry* src) {
    *dst = *src;
}

// fn_1_2B623C: sort entries [lo, hi] by key
extern "C" void fn_1_2B623C(SortEntry* base, s32 lo, s32 hi) {
    while (lo < hi) {
        s32 mid = (lo + hi) >> 1;
        float pivot = base[mid].key;
        s32 i = lo;
        s32 j = hi;
        for (;;) {
            while (base[i].key < pivot) i++;
            while (pivot < base[j].key) j--;
            if (j >= i) {
                if (j > i) {
                    SortEntry tmp = base[i];
                    base[i] = base[j];
                    base[j] = tmp;
                }
                i++;
                j--;
            }
            if (i > j) break;
        }
        if (lo < j) fn_1_2B623C(base, lo, j);
        if (i >= hi) break;
        lo = i;
    }
}

// fn_1_2B620C: sort the first `count` entries
extern "C" void fn_1_2B620C(SortEntry* base, s32 count) {
    if (count > 1) fn_1_2B623C(base, 0, count - 1);
}

// Shapes used by fn_1_2B6588. Three (lo, hi) pairs of floats at 0x0C..0x24,
// a u32 tag at 0xB8 on the source; the owner keeps a u32 tag at 0x30.
struct ShapeSrc {
    u32 pad00[3];      // 0x00
    float ax[6];       // 0x0C: (lo, hi) per axis
    u32 pad24[0x94 / 4];
    u32 tag;           // 0xB8
};

struct ShapeOwner {
    u32 pad00[0x30 / 4];
    u32 tag;           // 0x30
};

// fn_1_2B6588: longest of the three axes, scaled by 0.66 when the source tag
// matches the owner tag plus 0x20*k; writes the three axis indices to idx and
// the three weights to out. A NULL source gives indices 0,1,2 and zero weights.
extern "C" void fn_1_2B6588(const ShapeOwner* owner, const ShapeSrc* src, s32* idx, float* out) {
    if (!src) {
        idx[0] = 0;
        idx[1] = 1;
        idx[2] = 2;
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    float t[3];
    float best = 0.0f;
    s32 bi = 0;
    for (s32 k = 0; k < 3; k++) {
        float len = src->ax[2 * k + 1] - src->ax[2 * k];
        if (src->tag == owner->tag + 0x20 * k) len = len * 0.66f;
        t[k] = len;
        if (len > best) {
            best = len;
            bi = k;
        }
    }
    idx[0] = bi;
    out[0] = 0.0f;
    s32 a = (bi + 1) % 3;
    s32 b = (bi + 2) % 3;
    // weight of an axis: 0.05 * (16 * x^3), x = (best - t) / best
    float x1, x2;
    if (t[a] < t[b]) {
        idx[1] = b;
        idx[2] = a;
        x1 = (best - t[b]) / best;
        x2 = (best - t[a]) / best;
    } else {
        idx[1] = a;
        idx[2] = b;
        x1 = (best - t[a]) / best;
        x2 = (best - t[b]) / best;
    }
    out[1] = 0.05f * (16.0f * (x1 * (x1 * x1)));
    out[2] = 0.05f * (16.0f * (x2 * (x2 * x2)));
}
