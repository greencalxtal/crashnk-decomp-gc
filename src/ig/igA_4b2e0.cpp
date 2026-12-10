// Engine unit .text 0x8004B2E0..0x8004B32C (1 function, 0x4C bytes).
//
// Finds the pool entry that owns `p` and calls its virtual slot at vtable
// +0xE4 with (entry, p). A null argument or no entry does nothing.
//
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned long u32;

struct VTable {
    u32 pad00[0x39];             // 0x00
    void (*release)(void*, void*); // 0xE4
};

struct Entry {
    VTable* vtable;              // 0x00
};

extern "C" Entry* fn_8004E358(void* p);

extern "C" void fn_8004B2E0(void* p) {
    if (p != 0) {
        Entry* entry = fn_8004E358(p);
        if (entry != 0)
            (*(void (**)(void*, void*))((char*)*(void**)entry + 0xE4))(entry, p);
    }
}
