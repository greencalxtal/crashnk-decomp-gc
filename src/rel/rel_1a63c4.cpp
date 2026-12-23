// REL unit .text 0x1A63C4..0x1A64D4 (GUI container helper, from tu_1a4574).
//
// Append-if-absent on the container at arg0: a fixed-capacity array of
// keys whose own virtual (vtable pointer at +8) compares a candidate entry
// with an element. Returns false when the entry is null, the array is
// full, or the key already exists; otherwise stores it at the end and bumps
// the count.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;

struct Entry {
    u32 key;                        // 0x00
};

// The vtable pointer sits after the first two members (+0x08).
struct Container {
    s32 capacity;                   // 0x00
    u32* keys;                      // 0x04
    virtual bool equal(Entry* entry, u32* key); // vtable +0x08
    u32 pad0C;                      // 0x0C
    s32 count;                      // 0x10
};

template <class T>
static inline bool findKey(Container& self, T* entry, bool& absent) {
    for (s32 i = 0; i < self.count; i++) {
        if (self.equal(entry, &self.keys[i])) {
            absent = false;
            return true;
        }
    }
    return false;
}

extern "C" bool fn_1_1A63C4(Container* self, Entry* entry) {
    if (entry == 0) {
        return false;
    }
    if (self->capacity <= self->count) {
        return false;
    }
    bool absent = true;
    findKey(*self, entry, absent);
    if (!absent) {
        return false;
    }
    self->keys[self->count] = entry->key;
    self->count++;
    return true;
}
