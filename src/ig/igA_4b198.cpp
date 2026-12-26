// Engine unit .text 0x8004B198..0x8004B1D4 (1 function, 0x3C bytes).
//
// Forwards two arguments to virtual slot +0xBC of the singleton at
// lbl_802334E4 (the receiver is the singleton).
//
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef unsigned long u32;

struct VTable {
    u32 pad00[0x2F];        // 0x00
    void (*fn)(void*, void*, void*);  // 0xBC
};

struct Obj {
    VTable* vtable;  // 0x00
};

extern "C" Obj* lbl_802334E4;

typedef void* (*Fn)(void*, void*, void*);

extern "C" void* fn_8004B198(void* a, void* b) {
    Fn fn = *(Fn*)(*(u8**)lbl_802334E4 + 0xBC);
    return fn(lbl_802334E4, a, b);
}
