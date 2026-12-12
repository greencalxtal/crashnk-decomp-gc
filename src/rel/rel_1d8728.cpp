// REL unit .text 0x1D8728..0x1D8A30: binary search for a key by its handle
// pointer in the 0x58-byte keyed table (the container of rel_1d8454).
// The local Key a starts with 20 ids of -1; each probe copies the entry at
// mid into a (releasing the previous handle, keeping count-1 ids), compares
// pointers, and narrows [lo, hi]. When the range collapses the entry at lo
// is checked once more. Returns the index, or -1 (also when count is 0).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct RefObj {
    void* vt;   // 0x0
    int count;  // 0x4
};

struct Key {
    RefObj* ptr;  // 0x0
    int ids[20];  // 0x4
    int count;    // 0x54
};

struct Container {
    char pad[8];
    int count;    // 0x8
    Key* entries; // 0x10
};

extern "C" {
void fn_800590E4(void* p);
}

static void release(RefObj* p) {
    if (!p)
        return;
    p->count--;
    if ((p->count & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static void keep(RefObj* p) {
    if (p)
        p->count++;
}

static void copyEntry(Key* dst, Key* src) {
    RefObj* p = src->ptr;
    keep(p);
    release(dst->ptr);
    dst->ptr = p;
    for (int i = 0; i < src->count; i++)
        dst->ids[i] = src->ids[i];
    dst->count = src->count;
}

extern "C" int fn_1_1D8728(Container* c, Key* key) {
    Key a;
    a.ptr = 0;
    a.count = 0;
    for (int i = 0; i < 20; i++)
        a.ids[i] = -1;

    RefObj* target = key->ptr;
    int lo = 0;
    int hi = c->count - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        copyEntry(&a, &c->entries[mid]);
        if (a.ptr < target) {
            lo = mid + 1;
        } else if (a.ptr > target) {
            hi = mid - 1;
        } else {
            release(a.ptr);
            a.ptr = 0;
            return mid;
        }
    }

    if (c->count == 0) {
        release(a.ptr);
        a.ptr = 0;
        return -1;
    }
    copyEntry(&a, &c->entries[lo]);
    if (a.ptr != target) {
        release(a.ptr);
        a.ptr = 0;
        return -1;
    }
    release(a.ptr);
    a.ptr = 0;
    return lo;
}
