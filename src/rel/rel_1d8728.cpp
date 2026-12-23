// REL unit .text 0x1D8728..0x1D8A30: binary search of the handle-keyed table.
// Returns the index of the entry whose handle pointer equals key's, or -1.

typedef unsigned char u8;

extern "C" void fn_800590E4(void* object);

struct RefObj {
    void* vt;   // 0x0
    int count;  // 0x4
    int unk8;   // 0x8
};

static inline void release(RefObj* p) {
    if (p != 0) {
        p->count--;
        if ((p->count & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Owning handle.
struct Ref {
    RefObj* p;
    Ref(RefObj* o) : p(o) { if (p != 0) p->count++; }
    Ref(const Ref& o) : p(o.p) { if (p != 0) p->count++; }
    ~Ref() { release(p); }
    Ref& operator=(RefObj* n) {
        if (n != 0) n->count++;
        release(p);
        p = n;
        return *this;
    }
    Ref& operator=(const Ref& o) { return *this = o.p; }
};

// 0x58-byte entry of the sorted table: handle, up to 20 ids, id count.
struct Key {
    Ref ptr;     // 0x0
    int ids[20]; // 0x4
    int count;   // 0x54

    Key() : ptr((RefObj*) 0), count(0) {
        ptr = (RefObj*) 0;
        for (int i = 0; i < 20; i++) ids[i] = -1;
    }
    ~Key() { ptr = (RefObj*) 0; }
    Key& operator=(const Key& o) {
        ptr = o.ptr;
        for (int i = 0; i < o.count; i++) ids[i] = o.ids[i];
        count = o.count;
        return *this;
    }
};

struct Container {
    u8 pad0[8];
    int count;    // 0x8
    u8 padC[4];
    Key* entries; // 0x10
};

extern "C" int fn_1_1D8728(Container* c, Ref* key) {
    Key tmp;
    int lo = 0;
    int hi = c->count - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        tmp = c->entries[mid];
        if (tmp.ptr.p < key->p) {
            lo = mid + 1;
        } else if (tmp.ptr.p > key->p) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (c->count == 0) return -1;
    tmp = c->entries[lo];
    if (key->p < tmp.ptr.p || key->p > tmp.ptr.p) return -1;
    return lo;
}
