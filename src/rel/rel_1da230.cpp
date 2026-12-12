// REL unit .text 0x1DA230..0x1DA4C4 (VV rendering: lower_bound search of the
// 0x58-byte keyed table by handle pointer).
//
// Same Key/Container layout as rel_1d8728. The local Key's destructor
// releases ptr (each return path also releases and nulls it explicitly, as
// retail's duplicated release blocks show). Each probe copies entries[mid]
// into the local (keeping the new handle, releasing the old, copying the
// ids), compares ptr with the target key->ptr and narrows [lo, hi]. When
// the range collapses, entries[lo] is compared directly: lo+1 when below
// the target, else lo (0 when the container is empty).

struct RefObj {
    void* vt;
    int count;
};

extern "C" void fn_800590E4(void* p);

static inline void releaseRef(RefObj* p) {
    if (!p)
        return;
    p->count--;
    if ((p->count & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(RefObj* p) {
    if (p)
        p->count++;
}

struct Key {
    RefObj* ptr;
    int ids[20];
    int count;
    ~Key() { releaseRef(ptr); }
};

struct Container {
    char pad[8];
    int count;
    Key* entries;
};

static inline void copyEntry(Key* dst, Key* src) {
    RefObj* p = src->ptr;
    keepRef(p);
    releaseRef(dst->ptr);
    dst->ptr = p;
    for (int i = 0; i < src->count; i++)
        dst->ids[i] = src->ids[i];
    dst->count = src->count;
}

extern "C" int fn_1_1DA230(Container* c, Key* key) {
    Key a;
    a.ptr = 0;
    a.count = 0;
    for (int i = 0; i < 20; i++)
        a.ids[i] = -1;

    Key* entries = c->entries;
    RefObj* target = key->ptr;
    int lo = 0;
    int hi = c->count - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        copyEntry(&a, &entries[mid]);
        if (a.ptr < target) {
            lo = mid + 1;
        } else if (a.ptr > target) {
            hi = mid - 1;
        } else {
            releaseRef(a.ptr);
            a.ptr = 0;
            return mid;
        }
    }

    if (c->count == 0) {
        releaseRef(a.ptr);
        a.ptr = 0;
        return 0;
    }
    if (entries[lo].ptr < target) {
        releaseRef(a.ptr);
        a.ptr = 0;
        return lo + 1;
    }
    releaseRef(a.ptr);
    a.ptr = 0;
    return lo;
}
