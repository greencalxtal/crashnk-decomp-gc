// Engine unit .text 0x80046208..0x80046258 (1 function, 0x50 bytes).
//
// Removes element `index` from a growable array by shifting the following
// elements down one slot and decrementing the count. Returns the removed
// index, or -1 when it is out of range.
//
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned long u32;

struct Array {
    u32 pad00[2];  // 0x00
    u32* items;    // 0x08
    int count;     // 0x0C
};

extern "C" int fn_80046208(Array* self, int index) {
    int i = index;
    while (i < self->count - 1) {
        self->items[i] = self->items[i + 1];
        i++;
    }
    if (index < self->count) {
        self->count = self->count - 1;
        return index;
    }
    return -1;
}
