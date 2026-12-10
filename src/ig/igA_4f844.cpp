// Engine unit .text 0x8004F844..0x8004F888 (1 function, 0x44 bytes).
//
// Linear search of a pool's item array for `item`; returns its index or -1.
//
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned long u32;

struct Pool {
    void** items;  // 0x00
    int count;     // 0x04
};

extern "C" int fn_8004F844(Pool* pool, void* item) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->items[i] == item)
            return i;
    }
    return -1;
}
