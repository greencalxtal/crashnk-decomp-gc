// Engine unit .text 0x8004E358..0x8004E584 (3 functions, 0x22C bytes):
// the two-global object pool of the engine memory subsystem.
//
// fn_8004E358 scans both pools (lbl_802334F0 first, then lbl_802334EC) from
// the last entry down and returns the first entry whose virtual check (+0x78)
// and accept (+0x12C, with the argument) both return true.
// fn_8004E494 maps an object to its pool slot: bit 0 selects the pool, the
// rest is the index. fn_8004E544 reads a slot back.
//
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef unsigned long u32;

struct Pool {
    u32* items;  // 0x00
    int count;   // 0x04
};

struct VTable {
    u32 pad00[0x1E];              // 0x00
    bool (*check)(void*);         // 0x78
    u32 pad7C[0x2C];              // 0x7C
    bool (*accept)(void*, void*); // 0x12C
};

struct Entry {
    VTable* vtable;  // 0x00
};

extern "C" Pool* lbl_802334F0;
extern "C" Pool* lbl_802334EC;
extern "C" u8* lbl_802329D0;

extern "C" int fn_8004F844(Pool* pool, void* item);

extern "C" void* fn_8004E358(void* arg) {
    Pool** base = &lbl_802334F0;
    for (int i = (*base)->count - 1; i >= 0; i--) {
        Entry* entry = (Entry*)(*base)->items[i];
        if (entry != 0 && entry->vtable->check(entry) && entry->vtable->accept(entry, arg))
            return entry;
    }
    base = &lbl_802334EC;
    for (int i = (*base)->count - 1; i >= 0; i--) {
        Entry* entry = (Entry*)(*base)->items[i];
        if (entry != 0 && entry->vtable->check(entry) && entry->vtable->accept(entry, arg))
            return entry;
    }
    return 0;
}

// The virtual call at vtable +0x68 is modelled as a table entry.
typedef bool (*Slot68)(void*);

extern "C" u32 fn_8004E494(Entry* object) {
    if (*lbl_802329D0 != 0) {
        Slot68 slot68 = *(Slot68*)((u8*)object->vtable + 0x68);
        if (!slot68(object))
            return (u32)fn_8004F844(lbl_802334EC, object) << 1;
    }
    if (*lbl_802329D0 == 0)
        return 0;
    return ((u32)fn_8004F844(lbl_802334F0, object) << 1) | 1;
}

extern "C" u32 fn_8004E544(u32 id) {
    if (id & 1)
        return lbl_802334F0->items[id >> 1];
    return lbl_802334EC->items[id >> 1];
}
