// REL unit .text 0x21670..0x21728 (inside auto/tu_021670): maximum of one
// 20-byte group of the table at +0x158.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// For group `index`, walks its count and keeps the largest value returned by
// fn_1_2159C for the group's indices (the retail code calls it twice on the
// non-maximum path). Names are local placeholders: only offsets and call
// targets are verified from retail.

typedef float f32;

struct Group {
    int count;    // 0x00
    int index[];  // 0x04
};

struct Table {
    char pad[0x158];
    Group* groups;   // 0x158
};

extern "C" f32 fn_1_2159C(void* p, int i);

extern "C" f32 fn_1_21670(Table* t, int index) {
    Group* g = (Group*)((char*)t->groups + index * 0x14);
    f32 best = 0.0f;
    for (int i = 0; i < g->count; i++) {
        int entry = g->index[i];
        f32 v = fn_1_2159C(t, entry);
        if (best > v) {
            v = best;
        } else {
            v = fn_1_2159C(t, entry);
        }
        best = v;
    }
    return best;
}
