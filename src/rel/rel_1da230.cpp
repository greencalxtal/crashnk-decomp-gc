// REL unit .text 0x1DA230..0x1DA4C4 (VV rendering: sorted key lookup).
//
// Binary search by object pointer in the sorted 0x58-byte key container that
// rel_1d80b0.cpp fills: returns the index of the key, or the position where it
// has to be inserted. Every probe copies the entry, as in retail.
// Names are local placeholders: only offsets, call key->object.ps and the refcount
// protocol are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Object {
    void* vt;       // 0x00
    s32 refcount;   // 0x04
};

extern "C" void fn_800590E4(void* object);

// Decrement the reference count and free the object when its low 23 bits
// reach zero.
static inline void release(Object* o) {
    if (o != 0) {
        o->refcount--;
        if ((o->refcount & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

// Owning handle.
struct Ref {
    Object* p;
    Ref() : p(0) {}
    ~Ref() { release(p); }
    Ref& operator=(Object* n) {
        if (n != 0) {
            n->refcount++;
        }
        release(p);
        p = n;
        return *this;
    }
};

struct Key {
    Ref object;     // 0x00
    s32 ids[20];    // 0x04
    s32 count;      // 0x54

    Key() : count(0) {
        object = 0;
        for (s32 i = 0; i < 20; i++) {
            ids[i] = -1;
        }
    }
    ~Key() { object = 0; }
    Key& operator=(const Key& o) {
        object = o.object.p;
        for (s32 i = 0; i < o.count; i++) {
            ids[i] = o.ids[i];
        }
        count = o.count;
        return *this;
    }
};

struct Container {
    u8 pad00[8];
    s32 count;      // 0x08
    s32 pad0C;      // 0x0C
    Key* entries;   // 0x10
};

extern "C" s32 fn_1_1DA230(const Container* self, const Key* key) {
    Key probe;
    s32 lo = 0;
    s32 hi = self->count - 1;

    while (lo < hi) {
        s32 mid = (lo + hi) >> 1;
        probe = self->entries[mid];
        if (probe.object.p < key->object.p) {
            lo = mid + 1;
        } else if (probe.object.p > key->object.p) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (self->count == 0) {
        return 0;
    }
    if (self->entries[lo].object.p < key->object.p) {
        return lo + 1;
    }
    return lo;
}
